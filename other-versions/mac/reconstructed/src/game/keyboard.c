/* Keyboard shortcuts recovered from Macintosh CODE15:0000. */

#include "gato.h"

static void torpedo_key(GameState *game,short h,short v)
{
  Point point;

  SetPt(&point,h,v);
  handle_torpedo_panel_click(&game->sub,&point);
}

static void periscope_key(GameState *game,short h,short v)
{
  Point point;

  SetPt(&point,h,v);
  handle_periscope_control_click(game,&point);
}

static void helm_key(GameState *game,short h,short v)
{
  Point point;

  SetPt(&point,h,v);
  click_rudder_planes(&game->sub,&point);
}

static void throttle_key(GameState *game,short v)
{
  Point point;

  SetPt(&point,360,v);
  set_throttle_from_click(&game->sub.throttle,&point);
}

static void power_key(GameState *game,short v)
{
  Point point;

  SetPt(&point,460,v);
  click_power_buttons(&game->sub,&point);
}

void handle_game_key(GameState *game,char key)
{
  Sub *sub;
  ShipSlot *tender;

  sub = &game->sub;
  tender = &sub->ships[0];
  switch (key) {
  case '7': torpedo_key(game,267,47); break;
  case '8': torpedo_key(game,292,47); break;
  case '9': torpedo_key(game,267,57); break;
  case '0': torpedo_key(game,292,57); break;
  case '1': torpedo_key(game,267,69); break;
  case '2': torpedo_key(game,292,69); break;
  case '3': torpedo_key(game,317,69); break;
  case '4': torpedo_key(game,267,79); break;
  case '5': torpedo_key(game,292,79); break;
  case '6': torpedo_key(game,318,79); break;
  case '-': torpedo_key(game,244,52); break;
  case '`': torpedo_key(game,244,74); break;

  case 'I': periscope_key(game,453,22); break;
  case 'J': periscope_key(game,446,29); break;
  case 'K': periscope_key(game,475,30); break;
  case 'L': periscope_key(game,460,29); break;
  case '<': periscope_key(game,453,37); break;

  case 'i': helm_key(game,404,28); break;
  case 'j': helm_key(game,383,49); break;
  case 'k': helm_key(game,404,48); break;
  case 'l': helm_key(game,426,49); break;
  case ',': helm_key(game,404,69); break;

  case 'q': case 'Q': throttle_key(game,70); break;
  case 'w': case 'W': throttle_key(game,61); break;
  case 'e': case 'E': throttle_key(game,52); break;
  case 'r': case 'R': throttle_key(game,43); break;
  case 't': case 'T': throttle_key(game,34); break;
  case 'y': case 'Y': throttle_key(game,25); break;

  case 'b': case 'B': power_key(game,53); break;
  case 'o': case 'O': power_key(game,65); break;
  case 'd': case 'D': power_key(game,77); break;

  case 'P': case 'p':
    SelectWindow(mini_chart_port);
    SelectWindow(damage_port);
    SelectWindow(periscope_port);
    periscope_mode = true;
    map_mode = false;
    break;
  case 'M': case 'm':
    SelectWindow(chart_port);
    SelectWindow(panel_port);
    periscope_mode = false;
    map_mode = true;
    break;
  case 'C': case 'c':
    if (sub->depth.value < 1500) {
      SelectWindow(mini_chart_port);
      SelectWindow(damage_port);
      SelectWindow(view_port);
      periscope_mode = false;
      map_mode = false;
    }
    break;
  case 'G': case 'g':
    plot_sub_on_chart(sub->x,sub->y);
    break;
  case 'S': case 's':
    if (((tender->x / 50000 == sub->x / 50000) &&
         (tender->y / 50000 == sub->y / 50000)) || map_mode) {
      if (tender->hit_points < 1)
        SysBeep(3);
      else
        plot_sub_on_chart(tender->x,tender->y);
    }
    break;
  default:
    break;
  }
}
