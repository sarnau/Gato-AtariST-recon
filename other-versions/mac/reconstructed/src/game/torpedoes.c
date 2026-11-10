/* Torpedo operations recovered from Macintosh CODE1. */

#include "../gato.h"

/* CODE1:15A8. */
void torpedo_update(TubePanel *tube_panel)
{
  long step;
  short sine;
  short tube;
  TubeSlot *slot;

  for (tube = 1; tube < 11; tube++) {
    slot = &tube_panel->tubes[tube];
    if (slot->run_time > 0) {
      slot->run_time -= delta_ticks;
      if (slot->load == LOAD_TORPEDO) {
        step = delta_ticks * 14;
        sine = isin((short)(slot->heading / 100));
        slot->x += sine * step / 10000;
        sine = isin((short)(slot->heading / 100 + 90));
        slot->y -= sine * step / 10000;
        slot->x10 = (short)(slot->x / 10);
        slot->y10 = (short)(slot->y / 10);
      }
      if (slot->run_time < 1) {
        slot->active = TUBE_IDLE;
        slot->load = LOAD_TORPEDO;
        SetPort(panel_port);
        draw_tube_button(tube_panel,tube);
      }
    }
  }
}

/* CODE1:1B74. */
void launch_torpedo(Sub *sub,short tube)
{
  TubeSlot *torpedo;

  torpedo = &sub->tube_panel.tubes[(byte)tube];
  torpedo->active = TUBE_FIRED;
  FillRect(&torpedo->rect,black_pattern);
  torpedo->x = sub->x;
  torpedo->y = sub->y;
  torpedo->x10 = sub->x10;
  torpedo->y10 = sub->y10;
  if ((byte)tube < 7) {
    torpedo->heading = sub->heading.value;
  }
  else {
    torpedo->heading = (sub->heading.value + 18000) % 36000;
  }
  torpedo->run_time = (long)sub_settings.torpedo_speed * 1350;
  sub->tube_panel.torpedoes--;
  draw_torpedo_count(&sub->tube_panel);
}

/* CODE1:3332. */
void lay_mine(TubeSlot *tube,Sub *sub,int x10,int y10,int tube_number)
{
  MineSlot *mine;

  tube->run_time = 3000;
  tube->active = TUBE_FIRED;
  ++sub->next_mine_slot;
  if (sub->next_mine_slot == 11)
    sub->next_mine_slot = 1;
  if (sub_condition.mine_slots_used < sub->next_mine_slot)
    sub_condition.mine_slots_used = sub->next_mine_slot;
  mine = &sub->laid_mines[sub->next_mine_slot];
  mine->timer = 3600 * tube->mine_delay;
  mine->x10 = x10;
  mine->y10 = y10;
  FillRect(&tube->rect,black_pattern);
  if (sub->selected_tube == tube_number) {
    SetPort(panel_port);
    FillOval(&sub->mine_ready_lamp,white_pattern);
  }
}

/* CODE1:5BD4. */
void remove_mine(Sub *sub,short index)
{
  short mine;

  for (mine = index; mine < sub_condition.mine_slots_used; mine++) {
    sub->laid_mines[mine] = sub->laid_mines[mine + 1];
  }
  sub->next_mine_slot = (byte)sub_condition.mine_slots_used;
  sub_condition.mine_slots_used--;
}

/* CODE1:171E. */
void mines_update(Sub *sub,MissionHeader *mission)
{
  long quadrant;
  short mine;
  MineSlot *slot;

  for (mine = 1; mine <= sub_condition.mine_slots_used; mine++) {
    slot = &sub->laid_mines[mine];
    if (slot->timer <= 0) {
      if (mission->category == MISSION_MINE && slot->timer != -32000 &&
          mission_progress.task_done == TASK_IN_PROGRESS) {
        slot->timer = -32000;
        quadrant = slot->x10 / 5000 + 1 + (3 - slot->y10 / 5000) * 5;
        if (quadrant == mission->target_quadrant) {
          mission_progress.mission_count++;
          if (mission_progress.mission_count == mission->required &&
              (mission->hours < 15 ||
               mission_progress.mission_clock < (long)mission->hours * 3600)) {
            mission_progress.task_done = TASK_DONE;
            alert("Mines laid successfully.  Return to allied area to complete your mission.");
          }
        }
      }

      if (game_status.level < 3 && map_mode) {
        SetPort(chart_port);
        PenSize(2,2);
        draw_dot((short)(slot->x10 / 91 + 18),(short)(slot->y10 / 91));
        PenSize(1,1);
      }
      if (game_status.level < 6 && !map_mode &&
          slot->x10 / 5000 == sub->x10 / 5000 &&
          slot->y10 / 5000 == sub->y10 / 5000) {
        SetPort(mini_chart_port);
        PenSize(2,2);
        draw_dot((short)(slot->x10 / 45),(short)(slot->y10 / 45));
        PenSize(1,1);
      }
    }
    else if (slot->timer != -32000) {
      slot->timer -= mission_delta_ticks;
    }
  }
}
