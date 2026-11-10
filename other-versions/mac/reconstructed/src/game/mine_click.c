/* Mine-control window clicks recovered from Macintosh CODE13:0702. */

#include "gato.h"

void handle_mine_panel_click(Sub *sub,Point *point)
{
  Rect *controls[MINE_CONTROL_COUNT];
  MinePanelControl control;
  TubeSlot *tube;
  long index;

  SetPort(panel_port);
  GlobalToLocal(point);

  controls[MINE_CONTROL_TUBE_UP] = &sub->selected_tube_up_button;
  controls[MINE_CONTROL_TUBE_DOWN] = &sub->selected_tube_down_button;
  controls[MINE_CONTROL_DELAY_UP] = &sub->mine_delay_up_button;
  controls[MINE_CONTROL_DELAY_DOWN] = &sub->mine_delay_down_button;
  controls[MINE_CONTROL_LOAD] = &sub->mine_ready_lamp;

  control = (MinePanelControl)-1;
  for (index = 0; index < MINE_CONTROL_COUNT; index++) {
    if (PtInRect(*point,controls[index]))
      control = (MinePanelControl)index;
  }

  switch (control) {
  case MINE_CONTROL_TUBE_UP:
    if (sub->selected_tube < 10) {
      sub->selected_tube++;
      draw_mine_control_panel(sub);
    }
    break;
  case MINE_CONTROL_TUBE_DOWN:
    if (sub->selected_tube > 1) {
      sub->selected_tube--;
      draw_mine_control_panel(sub);
    }
    break;
  case MINE_CONTROL_DELAY_UP:
    tube = &sub->tube_panel.tubes[sub->selected_tube];
    if (tube->mine_delay < 10) {
      tube->mine_delay++;
      draw_mine_control_panel(sub);
    }
    break;
  case MINE_CONTROL_DELAY_DOWN:
    tube = &sub->tube_panel.tubes[sub->selected_tube];
    if (tube->mine_delay > 1) {
      tube->mine_delay--;
      draw_mine_control_panel(sub);
    }
    break;
  case MINE_CONTROL_LOAD:
    tube = &sub->tube_panel.tubes[sub->selected_tube];
    if (tube->run_time < 1) {
      if (tube->load == LOAD_MINE) {
        tube->load = LOAD_TORPEDO;
        sub->mines++;
      }
      else if (sub->mines > 0) {
        tube->load = LOAD_MINE;
        sub->mines--;
      }
      draw_tube_button(&sub->tube_panel,sub->selected_tube);
      draw_mine_control_panel(sub);
      draw_mines_left(sub);
    }
    break;
  default:
    break;
  }
}
