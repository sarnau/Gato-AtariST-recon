/* Torpedo door and firing clicks recovered from Macintosh CODE13:0234. */

#include "gato.h"

void handle_torpedo_panel_click(Sub *sub,Point *point)
{
  TubePanel *panel;
  TubeSlot *tube;
  short selected;
  short index;

  panel = &sub->tube_panel;
  if (PtInRect(*point,&panel->stern_door_lamp) &&
      game_status.damaged_systems[SYS_FORWARD_TORPEDO] == SYSTEM_INTACT) {
    panel->stern_open = panel->stern_open == DOORS_CLOSED ?
                        DOORS_OPEN : DOORS_CLOSED;
    InvertOval(&panel->stern_door_lamp);
    play_sound(snd_torpedo_door,true);
  }
  if (PtInRect(*point,&panel->bow_door_lamp) &&
      game_status.damaged_systems[SYS_AFT_TORPEDO] == SYSTEM_INTACT) {
    panel->bow_open = panel->bow_open == DOORS_CLOSED ?
                      DOORS_OPEN : DOORS_CLOSED;
    InvertOval(&panel->bow_door_lamp);
    play_sound(snd_torpedo_door,true);
  }

  if (sub->depth.value >= 6000)
    return;

  selected = 0;
  for (index = 1; index < 11; index++) {
    if (PtInRect(*point,&panel->tubes[index].rect))
      selected = index;
  }
  if (selected == 0)
    return;

  tube = &panel->tubes[selected];
  if (tube->run_time >= 1)
    return;
  if (!((panel->bow_open == DOORS_OPEN && selected > 6) ||
        (panel->stern_open == DOORS_OPEN && selected < 7)))
    return;

  if (tube->load == LOAD_MINE) {
    lay_mine(tube,sub,sub->x10,sub->y10,selected);
  }
  else if (panel->torpedoes > 0) {
    launch_torpedo(sub,selected);
    play_sound(snd_torpedo_launch,true);
  }
}
