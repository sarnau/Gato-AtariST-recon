#include <assert.h>

#include "gato.h"

static long distances[16];
static short distance_index;
static bool point_in_land;
static bool point_in_mine;
static short purge_count;
static short compact_count;
static short tender_count;
static short unload_count;
static short alert_count;
static short damage_count;
static DamageSystem damage_system;
static short hit_count;
static HitResult hit_kind;
static short remove_count;
static short removed_index;

static void clear_bytes(void *memory,unsigned long count)
{
  byte *bytes;
  unsigned long i;

  bytes = (byte *)memory;
  for (i = 0; i < count; ++i)
    bytes[i] = 0;
}

static ShipSlot *reset_case(GameState *game)
{
  clear_bytes(game,sizeof(*game));
  clear_bytes(&game_status,sizeof(game_status));
  clear_bytes(&ship_settings,sizeof(ship_settings));
  clear_bytes(&sub_condition,sizeof(sub_condition));
  distance_index = 0;
  point_in_land = point_in_mine = false;
  purge_count = compact_count = tender_count = unload_count = 0;
  alert_count = damage_count = hit_count = remove_count = 0;
  return &game->sub.ships[1];
}

int distance(short x1,short y1,short x2,short y2)
{
  (void)x1;
  (void)y1;
  (void)x2;
  (void)y2;
  return distances[distance_index++];
}
void PurgeMem(MacLong bytes)
{
  assert(bytes == 0x800000L);
  ++purge_count;
}
MacLong CompactMem(MacLong bytes)
{
  assert(bytes == 0x800000L);
  ++compact_count;
  return bytes;
}
void tender_resupply(GameState *game) { (void)game; ++tender_count; }
void UnloadSeg(ProcPtr routine) { (void)routine; ++unload_count; }
void alert(char *text) { (void)text; ++alert_count; }
void damage_subsystem(Sub *sub,DamageSystem system)
{
  (void)sub;
  damage_system = system;
  ++damage_count;
}
void SetPt(Point *point,short h,short v) { point->h = h; point->v = v; }
Boolean PtInRgn(Point point,RgnHandle region)
{
  (void)point;
  assert(region == land_region);
  return point_in_land;
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
Boolean PtInRect(Point point,const Rect *rect)
{
  (void)point;
  (void)rect;
  return point_in_mine;
}
void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *game,
              HitResult kind)
{
  assert(mission == &game->sub.mission);
  assert(ship == &game->sub.ships[1]);
  hit_kind = kind;
  ++hit_count;
}
void remove_mine(Sub *sub,short index)
{
  (void)sub;
  removed_index = index;
  ++remove_count;
}

int main(void)
{
  GameState game;
  ShipSlot *ship;

  ship = reset_case(&game);
  ship->ship_class = SUB_TENDER;
  ship->course = 0;
  game.sub.heading.value = 0;
  game.sub.depth.value = 2000;
  distances[0] = 999;
  resolve_ship_contacts(ship,&game);
  assert(purge_count == 1 && compact_count == 1 && tender_count == 1);
  assert(unload_count == 1 && game_status.tender_visit == true);

  ship = reset_case(&game);
  ship->ship_class = SUB_TENDER;
  game_status.tender_visit = true;
  distances[0] = 1000;
  resolve_ship_contacts(ship,&game);
  assert(game_status.tender_visit == false && tender_count == 0);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  game.sub.depth.value = 4599;
  distances[0] = 24;
  resolve_ship_contacts(ship,&game);
  assert(game_status.sub_afloat == SUB_LOST && alert_count == 1);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  game.sub.depth.value = 5000;
  game.sub.periscope.up = PERISCOPE_UP;
  distances[0] = 24;
  resolve_ship_contacts(ship,&game);
  assert(damage_count == 1 && damage_system == SYS_PERISCOPE);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  ship->hit_points = 10;
  game_status.level = 8;
  ship_settings.hull_hardness[FREIGHTER] = 6;
  game.sub.tube_panel.tubes[1].active = TUBE_FIRED;
  game.sub.ships[1].course = 9000;
  distances[0] = 1000;
  distances[1] = 100;
  resolve_ship_contacts(ship,&game);
  assert(ship->hit_points == 8);
  assert(game.sub.tube_panel.tubes[1].active == TUBE_IDLE);
  assert(hit_count == 1 && hit_kind == HIT_DAMAGED);
  assert(unload_count == 1);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  ship->hit_points = 1;
  game_status.level = 8;
  ship_settings.hull_hardness[FREIGHTER] = 6;
  game.sub.tube_panel.tubes[1].active = TUBE_FIRED;
  game.sub.ships[1].course = 9000;
  distances[0] = 1000;
  distances[1] = 100;
  resolve_ship_contacts(ship,&game);
  assert(ship->hit_points < 1);
  assert(hit_count == 1 && hit_kind == HIT_SUNK);
  assert(HIT_SUNK == 0xff);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  ship->hit_points = 20;
  sub_condition.mine_slots_used = 1;
  game.sub.laid_mines[1].timer = 0;
  point_in_mine = true;
  distances[0] = 1000;
  resolve_ship_contacts(ship,&game);
  assert(ship->hit_points == 0);
  assert(remove_count == 1 && removed_index == 1);
  assert(hit_count == 1 && hit_kind == HIT_SUNK);

  ship = reset_case(&game);
  ship->ship_class = FREIGHTER;
  game.sub.tube_panel.tubes[1].active = TUBE_FIRED;
  point_in_land = true;
  distances[0] = 1000;
  resolve_ship_contacts(ship,&game);
  assert(game.sub.tube_panel.tubes[1].active == TUBE_IDLE);
  assert(hit_count == 0);
  return 0;
}
