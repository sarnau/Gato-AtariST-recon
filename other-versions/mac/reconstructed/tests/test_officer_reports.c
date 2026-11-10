#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short dialog_ids[16];
static int dialog_count;
static int dispose_count;
static int clear_count;
static char report_lines[16][4][128];
static short dialog_token;

static int text_equal(const char *left,const char *right)
{
  while (*left == *right) {
    if (*left == 0) {
      return 1;
    }
    left++;
    right++;
  }
  return 0;
}

static void copy_text(char *destination,const char *source)
{
  while ((*destination++ = *source++) != 0) {
  }
}

static void reset_game(GameState *game)
{
  int i;
  byte *bytes;

  bytes = (byte *)game;
  for (i = 0; i < (int)sizeof(*game); i++) {
    bytes[i] = 0;
  }
  bytes = (byte *)&game_status;
  for (i = 0; i < (int)sizeof(game_status); i++) {
    bytes[i] = 0;
  }
  bytes = (byte *)&ship_settings;
  for (i = 0; i < (int)sizeof(ship_settings); i++) {
    bytes[i] = 0;
  }
  bytes = (byte *)&mission_progress;
  for (i = 0; i < (int)sizeof(mission_progress); i++) {
    bytes[i] = 0;
  }
  bytes = (byte *)&sub_condition;
  for (i = 0; i < (int)sizeof(sub_condition); i++) {
    bytes[i] = 0;
  }
}

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  assert(storage == 0);
  assert(behind == (WindowPtr)-1L);
  dialog_ids[dialog_count] = resource_id;
  dialog_token = resource_id;
  return (DialogPtr)&dialog_token;
}

void SetPort(GrafPtr port)
{
  assert(port == (GrafPtr)&dialog_token);
}

void ParamText(char *line1,char *line2,char *line3,char *line4)
{
  if (line1 == 0) {
    assert(line2 == 0 && line3 == 0 && line4 == 0);
    clear_count++;
    return;
  }
  copy_text(report_lines[dialog_count][0],line1);
  copy_text(report_lines[dialog_count][1],line2);
  copy_text(report_lines[dialog_count][2],line3);
  copy_text(report_lines[dialog_count][3],line4);
  dialog_count++;
}

void ModalDialog(void *filter_proc,short *item_hit)
{
  assert(filter_proc == 0);
  *item_hit = 1;
}

void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_token);
  dispose_count++;
}

char *CtoPStr(char *text) { return text; }
char *PtoCStr(char *text) { return text; }

void strcpy(char *destination,const char *source)
{
  copy_text(destination,source);
}

void strcat(char *destination,const char *source)
{
  while (*destination != 0) {
    destination++;
  }
  copy_text(destination,source);
}

void integer_to_string(int value,char *buffer)
{
  char reversed[20];
  int count;
  int index;

  if (value == 0) {
    buffer[0] = '0';
    buffer[1] = 0;
    return;
  }
  count = 0;
  while (value > 0) {
    reversed[count++] = (char)('0' + value % 10);
    value /= 10;
  }
  for (index = 0; index < count; index++) {
    buffer[index] = reversed[count - index - 1];
  }
  buffer[count] = 0;
}

int distance(short x1,short y1,short x2,short y2)
{
  long dx;
  long dy;

  dx = x2 - x1;
  dy = y2 - y1;
  if (dx < 0) dx = -dx;
  if (dy < 0) dy = -dy;
  return dx + dy;
}

static void check_line(int report,int line,const char *expected)
{
  assert(text_equal(report_lines[report][line],expected));
}

int main(void)
{
  GameState game;

  reset_game(&game);
  game_status.damaged_systems[SYS_RADAR] = SYSTEM_DAMAGED;
  sonar_report(&game);
  assert(dialog_ids[0] == 2004);
  check_line(0,0,"Radar damaged.");
  check_line(0,1,"");

  reset_game(&game);
  game.sub.depth.value = 5000;
  sonar_report(&game);
  check_line(1,0,"Sub to deep for radar to operate.");

  reset_game(&game);
  game.sub.mission.ship_count = 1;
  game.sub.ships[0].x10 = 100;
  game.sub.ships[1].x10 = 200;
  sonar_report(&game);
  check_line(2,0,"No objects on the scope.");

  reset_game(&game);
  game.sub.mission.ship_count = 2;
  game.sub.ships[0].x10 = 900;
  game.sub.ships[0].hit_points = 1;
  game.sub.ships[1].x10 = 300;
  game.sub.ships[1].hit_points = 1;
  game.sub.ships[1].course = 12300;
  game.sub.ships[1].ship_class = DESTROYER;
  game.sub.ships[2].x10 = 3600;
  game.sub.ships[2].hit_points = 10;
  game_status.detection = 1;
  game_status.level = 2;
  ship_settings.cruise_speed = 7;
  ship_settings.battle_speed[DESTROYER] = 12;
  sonar_report(&game);
  check_line(3,0,"2 objects on the scope. Nearest object...");
  check_line(3,1,"Heading is 123 \241...");
  check_line(3,2,"Speed is 14 knots...");
  check_line(3,3,"Range 300 units.");

  reset_game(&game);
  game.sub.ships[0].hit_points = 1;
  game.sub.ships[0].x10 = 50;
  game.sub.ships[0].course = 9000;
  game.sub.ships[0].next_waypoint = 0;
  game_status.level = 1;
  ship_settings.cruise_speed = 6;
  sonar_report(&game);
  check_line(4,0,"1 object on the scope. Nearest object...");
  check_line(4,2,"Speed is 14 knots...");

  reset_game(&game);
  game.sub.battery.value = 100;
  game.sub.battery.low_level = 50;
  game.sub.fuel.value = 100;
  game.sub.fuel.low_level = 50;
  game.sub.oxygen.value = 10001;
  xo_report(&game);
  assert(dialog_ids[5] == 2002);
  check_line(5,0,"All secure Captain.");
  check_line(5,1,"");

  reset_game(&game);
  game.sub.power_flash.count = 1;
  game.sub.fuel.value = 1;
  game.sub.oxygen.value = 10000;
  game_status.damaged_systems[SYS_FUEL_TANK] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_DIVE_PLANES] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_RUDDER] = SYSTEM_DAMAGED;
  game_status.detection = 9001;
  game.sub.depth.value = 29999;
  sub_condition.hull_damage = 40;
  xo_report(&game);
  check_line(6,0,"Battery charging. Fuel leaking. O2 low.");
  check_line(6,1,"Dive planes damaged. Rudder damaged.");
  check_line(6,2,"We've been detected. ");
  check_line(6,3,"Extreme damage to sub.");

  reset_game(&game);
  game.sub.battery.value = 100;
  game.sub.fuel.value = 100;
  game.sub.oxygen.value = 10001;
  game_status.detection = 5;
  game.sub.depth.value = 29999;
  sub_condition.hull_damage = 20;
  xo_report(&game);
  check_line(7,0,"We might have lost them. ");
  check_line(7,1,"Sub moderately damaged.");

  reset_game(&game);
  game.sub.battery.value = 100;
  game.sub.fuel.value = 100;
  game.sub.oxygen.value = 10001;
  game_status.detection = 10000;
  mission_progress.tender_alert = 1;
  game.sub.depth.value = 30000;
  xo_report(&game);
  check_line(8,0,"Extreme Pressure on outer hull.");

  assert(dispose_count == 9);
  assert(clear_count == 9);
  puts("Mac officer-report tests passed");
  return 0;
}
