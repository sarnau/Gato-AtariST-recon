/* Mine and tube controls recovered from Macintosh CODE1. */

#include "gato.h"

void draw_tube_button(TubePanel *tube_panel,short tube)
{
  TubeSlot *slot;
  char text[10];

  slot = &tube_panel->tubes[tube];
  SetPort(gauge_port);
  EraseRect(&slot->rect);
  MoveTo(slot->text_x,slot->text_y);
  if (slot->load == LOAD_TORPEDO) {
    integer_to_string(tube,text);
    draw_string(text);
  }
  else {
    if (tube == 10)
      MoveTo(slot->text_x,slot->text_y + 4);
    DrawChar('M');
  }
}

void draw_mines_left(Sub *sub)
{
  char text[10];

  SetPort(panel_port);
  EraseRect(&sub->mines_left_rect);
  MoveTo(sub->mines_left_position.h,sub->mines_left_position.v);
  integer_to_string(sub->mines,text);
  draw_string(text);
}

void draw_panel_number(Rect *rect,Point *position,int value)
{
  char text[18];

  EraseRect(rect);
  integer_to_string(value,text);
  MoveTo(position->h,position->v);
  draw_string(text);
}

void draw_mine_control_panel(Sub *sub)
{
  TubeSlot *selected;

  SetPort(panel_port);
  selected = &sub->tube_panel.tubes[sub->selected_tube];
  if (selected->load == LOAD_MINE && selected->active == TUBE_IDLE)
    FillOval(&sub->mine_ready_lamp,black_pattern);
  else
    FillOval(&sub->mine_ready_lamp,white_pattern);
  draw_mines_left(sub);
  draw_panel_number(&sub->mine_delay_rect,&sub->mine_delay_position,
                    selected->mine_delay);
  draw_panel_number(&sub->selected_tube_rect,&sub->selected_tube_position,
                    sub->selected_tube);
}
