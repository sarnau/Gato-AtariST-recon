#include <assert.h>
#include <stdio.h>

#include "gato.h"

static const Rect *hit_rect;
static GrafPtr selected_port;
static int local_count;
static int panel_draws;
static int tube_draws;
static int mines_draws;
static TubePanel *drawn_panel;
static short drawn_tube;

void SetPort(GrafPtr port) { selected_port = port; }
void GlobalToLocal(Point *point) { (void)point; local_count++; }
Boolean PtInRect(Point point,const Rect *rect)
{ (void)point; return rect == hit_rect ? true : false; }
void draw_mine_control_panel(Sub *sub) { (void)sub; panel_draws++; }
void draw_tube_button(TubePanel *panel,short tube)
{ drawn_panel = panel; drawn_tube = tube; tube_draws++; }
void draw_mines_left(Sub *sub) { (void)sub; mines_draws++; }

static void reset_calls(void)
{
  hit_rect = 0;
  selected_port = 0;
  local_count = 0;
  panel_draws = 0;
  tube_draws = 0;
  mines_draws = 0;
  drawn_panel = 0;
  drawn_tube = 0;
}

int main(void)
{
  static const Sub empty_sub;
  static int port_storage;
  Sub sub;
  Point point;

  sub = empty_sub;
  point.v = 0;
  point.h = 0;
  panel_port = (GrafPtr)&port_storage;
  sub.selected_tube = 5;
  sub.tube_panel.tubes[5].mine_delay = 4;

  reset_calls();
  hit_rect = &sub.selected_tube_up_button;
  handle_mine_panel_click(&sub,&point);
  assert(selected_port == panel_port && local_count == 1);
  assert(sub.selected_tube == 6 && panel_draws == 1);

  reset_calls();
  hit_rect = &sub.selected_tube_down_button;
  handle_mine_panel_click(&sub,&point);
  assert(sub.selected_tube == 5 && panel_draws == 1);

  reset_calls();
  hit_rect = &sub.mine_delay_up_button;
  handle_mine_panel_click(&sub,&point);
  assert(sub.tube_panel.tubes[5].mine_delay == 5 && panel_draws == 1);

  reset_calls();
  hit_rect = &sub.mine_delay_down_button;
  handle_mine_panel_click(&sub,&point);
  assert(sub.tube_panel.tubes[5].mine_delay == 4 && panel_draws == 1);

  reset_calls();
  sub.mines = 2;
  sub.tube_panel.tubes[5].load = LOAD_TORPEDO;
  hit_rect = &sub.mine_ready_lamp;
  handle_mine_panel_click(&sub,&point);
  assert(sub.tube_panel.tubes[5].load == LOAD_MINE && sub.mines == 1);
  assert(tube_draws == 1 && panel_draws == 1 && mines_draws == 1);
  assert(drawn_panel == &sub.tube_panel && drawn_tube == 5);

  reset_calls();
  hit_rect = &sub.mine_ready_lamp;
  handle_mine_panel_click(&sub,&point);
  assert(sub.tube_panel.tubes[5].load == LOAD_TORPEDO && sub.mines == 2);
  assert(tube_draws == 1 && panel_draws == 1 && mines_draws == 1);

  reset_calls();
  sub.mines = 0;
  hit_rect = &sub.mine_ready_lamp;
  handle_mine_panel_click(&sub,&point);
  assert(sub.tube_panel.tubes[5].load == LOAD_TORPEDO && sub.mines == 0);
  assert(tube_draws == 1 && panel_draws == 1 && mines_draws == 1);

  reset_calls();
  sub.tube_panel.tubes[5].run_time = 1;
  hit_rect = &sub.mine_ready_lamp;
  handle_mine_panel_click(&sub,&point);
  assert(tube_draws == 0 && panel_draws == 0 && mines_draws == 0);

  puts("Mac mine-click tests passed");
  return 0;
}
