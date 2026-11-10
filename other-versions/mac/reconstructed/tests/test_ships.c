#include <assert.h>
#include <stdio.h>

#include "../src/gato.h"

static GrafPtr selected_port;
static const Rect *filled_rect;
static const Rect *filled_oval;
static const unsigned char *filled_oval_pattern;
static TubePanel *drawn_tube_panel;
static short drawn_tube;
static int alert_count;
static int power_draw_count;
static int flash_count;
static int helm_draw_count;
static int damage_count;
static DamageSystem last_damaged_system;
static WindowPtr selected_window;
static short random_result;
static short dot_h;
static short dot_v;
static int in_shoal;
static int in_land;
static int redraw_count;

long TickCount(void)
{
  return 0;
}

void SetPort(GrafPtr port)
{
  selected_port = port;
}

void FillRect(const Rect *rect,const Pattern pattern)
{
  (void)pattern;
  filled_rect = rect;
}

void FillOval(const Rect *rect,const Pattern pattern)
{
  filled_oval = rect;
  filled_oval_pattern = pattern;
}

void draw_torpedo_count(TubePanel *tube_panel)
{
  drawn_tube_panel = tube_panel;
}

void draw_tube_button(TubePanel *tube_panel,short tube)
{
  drawn_tube_panel = tube_panel;
  drawn_tube = tube;
}

void alert(char *text)
{
  (void)text;
  alert_count++;
}

void draw_power_buttons(PowerPanel *power)
{
  (void)power;
  power_draw_count++;
}

void draw_helm_buttons(Helm *helm)
{
  (void)helm;
  helm_draw_count++;
}

void flash_button(Flash *flash)
{
  (void)flash;
  flash_count++;
}

void damage_subsystem(Sub *sub,DamageSystem system)
{
  (void)sub;
  damage_count++;
  last_damaged_system = system;
}

short Random(void)
{
  return random_result;
}

void SelectWindow(WindowPtr window)
{
  selected_window = window;
}

void PenSize(short width,short height)
{
  (void)width;
  (void)height;
}

void PenMode(short mode)
{
  (void)mode;
}

void redraw_port(GrafPtr port,GameState *game)
{
  (void)port;
  (void)game;
  redraw_count++;
}

void draw_dot(short h,short v)
{
  dot_h = h;
  dot_v = v;
}

void SetPt(Point *point,short h,short v)
{
  point->h = h;
  point->v = v;
}

Boolean PtInRgn(Point point,RgnHandle region)
{
  (void)point;
  if (region == shoal_region) {
    return (Boolean)in_shoal;
  }
  if (region == land_region) {
    return (Boolean)in_land;
  }
  return false;
}

Fixed FixRatio(short numerator,short denominator)
{
  if (denominator == 0) {
    return 0;
  }
  return ((Fixed)numerator << 16) / denominator;
}

short AngleFromSlope(Fixed slope)
{
  (void)slope;
  return 0;
}

int main(void)
{
  ShipSlot ship = {0};

  chart_port = (GrafPtr)&ship;
  ship.ship_class = DESTROYER;
  ship.waypoint_x[1] = 1000;
  ship.waypoint_y[1] = 2000;
  ship.waypoint_x[2] = 3000;
  ship.waypoint_y[2] = 2000;
  ship_init(&ship);
  assert(selected_port == chart_port);
  assert(ship.x == 1000 && ship.y == 2000);
  assert(ship.next_waypoint == 2);
  assert(ship.course == 0);
  assert(ship.speed == 35);
  assert(ship.armed == SHIP_ARMED);
  assert(ship.hit_points == 45);

  {
    Sub sub = {0};
    char window_storage;

    view_window = (WindowPtr)&window_storage;
    delta_ticks = 10;
    sub_settings.dive_rate = 0;
    sub_settings.diesel_depth = 1;
    sub.helm.dive_planes = PLANES_DOWN;
    sub.depth.value = 4740;
    sub.power.mode = PROP_DIESEL;
    sub.power_flash.kind = FLASH_ON;
    game_status.aground = true;
    map_mode = false;
    periscope_mode = false;
    sub_depth(&sub);
    assert(sub.depth.value == 4750);
    assert(game_status.horizon_y == 35);
    assert(sub.helm.dive_planes == PLANES_DOWN);
    assert(helm_draw_count == 1);
    assert(selected_window == view_window);
    assert(periscope_mode == true);
    assert(sub.power.mode == PROP_OFF);
    assert(power_draw_count == 1 && flash_count == 1);

    sub.helm.dive_planes = PLANES_UP;
    sub.depth.value = 5;
    game_status.aground = false;
    sub_depth(&sub);
    assert(sub.depth.value == -5);
    assert(sub.helm.dive_planes == PLANES_CENTRE);
    assert(game_status.horizon_y == 69);

    sub.depth.value = 30001;
    sub.helm.dive_planes = PLANES_CENTRE;
    sub_settings.hull_strength = 2;
    sub_condition.pressure_strain = 359;
    sub_depth(&sub);
    assert(sub_condition.pressure_strain == 369);
    sub_condition.pressure_strain = 360;
    random_result = 32767;
    sub_depth(&sub);
    assert(damage_count == 1);
    assert(last_damaged_system == 13);
    assert(sub_condition.pressure_strain == 0);
    power_draw_count = 0;
    flash_count = 0;
  }

  {
    Sub sub = {0};
    TubeSlot *torpedo;

    sub.x = 12000;
    sub.y = 34000;
    sub.x10 = 1200;
    sub.y10 = 3400;
    sub.heading.value = 35000;
    sub.tube_panel.torpedoes = 5;
    sub_settings.torpedo_speed = 4;
    launch_torpedo(&sub,7);
    torpedo = &sub.tube_panel.tubes[7];
    assert(torpedo->active == TUBE_FIRED);
    assert(torpedo->x == 12000 && torpedo->y == 34000);
    assert(torpedo->x10 == 1200 && torpedo->y10 == 3400);
    assert(torpedo->heading == 17000);
    assert(torpedo->run_time == 5400);
    assert(filled_rect == &torpedo->rect);
    assert(sub.tube_panel.torpedoes == 4);
    assert(drawn_tube_panel == &sub.tube_panel);

    torpedo = &sub.tube_panel.tubes[4];
    torpedo->mine_delay = 3;
    sub.next_mine_slot = 10;
    sub.selected_tube = 4;
    sub_condition.mine_slots_used = 6;
    panel_port = (GrafPtr)&sub.power;
    lay_mine(torpedo,&sub,1234,5678,4);
    assert(torpedo->active == TUBE_FIRED && torpedo->run_time == 3000);
    assert(sub.next_mine_slot == 1);
    assert(sub_condition.mine_slots_used == 6);
    assert(sub.laid_mines[1].timer == 10800);
    assert(sub.laid_mines[1].x10 == 1234 && sub.laid_mines[1].y10 == 5678);
    assert(filled_rect == &torpedo->rect);
    assert(selected_port == panel_port);
    assert(filled_oval == &sub.mine_ready_lamp);
    assert(filled_oval_pattern == white_pattern);

    panel_port = (GrafPtr)&sub.tube_panel;
    torpedo = &sub.tube_panel.tubes[1];
    torpedo->active = TUBE_FIRED;
    torpedo->load = LOAD_TORPEDO;
    torpedo->heading = 0;
    torpedo->x = 1000;
    torpedo->y = 1000;
    torpedo->run_time = 2;
    delta_ticks = 1;
    torpedo_update(&sub.tube_panel);
    assert(torpedo->x == 1000);
    assert(torpedo->y == 986);
    assert(torpedo->x10 == 100 && torpedo->y10 == 98);
    torpedo_update(&sub.tube_panel);
    assert(torpedo->active == TUBE_IDLE);
    assert(selected_port == panel_port);
    assert(drawn_tube_panel == &sub.tube_panel && drawn_tube == 1);

    sub_condition.mine_slots_used = 3;
    sub.laid_mines[1].timer = 10;
    sub.laid_mines[2].timer = 20;
    sub.laid_mines[3].timer = 30;
    remove_mine(&sub,1);
    assert(sub.laid_mines[1].timer == 20);
    assert(sub.laid_mines[2].timer == 30);
    assert(sub.next_mine_slot == 3);
    assert(sub_condition.mine_slots_used == 2);

    sub.heading.value = 1000;
    sub.speed.value = 1000;
    sub.helm.rudder = RUDDER_RIGHT;
    sub_settings.turn_rate = 5;
    delta_ticks = 10;
    sub_turn(&sub);
    assert(sub.heading.value == 1055);

    sub.depth.value = 2200;
    sub.oxygen.value = 5;
    sub_settings.oxygen = 1;
    delta_ticks = 10;
    game_status.sub_afloat = SUB_AFLOAT;
    sub_oxygen(&sub);
    assert(sub.oxygen.value == -5);
    assert(game_status.sub_afloat == SUB_LOST && alert_count == 1);

    sub.power.mode = PROP_ELECTRIC;
    sub.throttle.setting = 1;
    sub.battery.value = 10;
    sub_settings.battery = 2;
    delta_ticks = 1;
    game_status.damaged_systems[SYS_BATTERY] = SYSTEM_INTACT;
    sub_power(&sub);
    assert(sub.battery.value == 0);
    assert(sub.power.mode == PROP_OFF && power_draw_count == 1);
    assert(flash_count == 0);

    shoal_region = (RgnHandle)&ship;
    land_region = (RgnHandle)&sub;
    in_shoal = 0;
    in_land = 0;
    sub.speed.value = 0;
    sub.throttle.setting = 2;
    sub.power.mode = PROP_DIESEL;
    sub.fuel.value = 100;
    sub_settings.acceleration = 3;
    delta_ticks = 2;
    sub_speed(&sub);
    assert(sub.speed.value == 6);
    assert(!game_status.aground);

    {
      GameState game = {0};
      game.sub.x = 100000;
      game.sub.y = 100000;
      game.sub.x10 = 10000;
      game.sub.y10 = 10000;
      game.sub.heading.value = 9000;
      game.sub.speed.value = 10000;
      delta_ticks = 1;
      map_mode = true;
      sub_move_position(&game);
      assert(game.sub.x == 100035 && game.sub.y == 100000);
      assert(game.sub.x10 == 10003 && game.sub.y10 == 10000);
      assert(selected_port == chart_port);
      assert(dot_h == (short)(game.sub.x / 909 + 18));
      assert(redraw_count == 0);
    }

    dot_h = 0;
    dot_v = 0;
    sub_condition.mine_slots_used = 2;
    sub.laid_mines[1].timer = 3;
    sub.laid_mines[2].timer = 0;
    sub.laid_mines[2].x10 = 1000;
    sub.laid_mines[2].y10 = 1000;
    sub.mission.category = MISSION_MINE;
    sub.mission.target_quadrant = 16;
    sub.mission.required = 1;
    sub.mission.hours = 15;
    mission_progress.task_done = TASK_IN_PROGRESS;
    mission_progress.mission_count = 0;
    game_status.level = 9;
    map_mode = false;
    mission_delta_ticks = 2;
    mines_update(&sub,&sub.mission);
    assert(sub.laid_mines[1].timer == 1);
    assert(sub.laid_mines[2].timer == -32000);
    assert(mission_progress.mission_count == 1);
    assert(mission_progress.task_done == TASK_DONE);
    assert(alert_count == 2);
    assert(dot_h == 0 && dot_v == 0);
  }
  puts("Mac ship tests passed");
  return 0;
}
