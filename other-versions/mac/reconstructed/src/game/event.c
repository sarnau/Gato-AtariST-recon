/* Macintosh Event Manager dispatch recovered from CODE1:25F0. */

#include "gato.h"

void handle_event(GameState *game)
{
  EventRecord event;
  WindowPtr window;
  short part;
  char key;

  if (!GetNextEvent(MAC_EVERY_EVENT,&event))
    return;
  if (copy_protection_failed != 0 && *copy_protection_clock >= 5283)
    return;

  switch (event.what) {
  case MAC_KEY_DOWN:
  case MAC_AUTO_KEY:
    key = (char)event.message;
    if ((event.modifiers & MAC_COMMAND_KEY) != 0) {
      handle_menu_command(MenuKey(key),game);
      UnloadSeg(handle_menu_command);
    }
    else if (!game_status.suspended) {
      SetPort(gauge_port);
      handle_game_key(game,key);
      UnloadSeg((ProcPtr)handle_game_key);
    }
    break;

  case MAC_MOUSE_DOWN:
    part = FindWindow(event.where,&window);
    switch (part) {
    case MAC_IN_MENU_BAR:
      handle_menu_command(MenuSelect(event.where),game);
      UnloadSeg(handle_menu_command);
      break;
    case MAC_IN_SYSTEM_WINDOW:
      SystemClick(&event,window);
      break;
    case MAC_IN_CONTENT:
      if (!game_status.suspended) {
        SetPort(window);
        handle_content_click(window,game,&event);
      }
      break;
    default:
      break;
    }
    break;

  case MAC_UPDATE_EVENT:
    window = (WindowPtr)(unsigned long)(uint32)event.message;
    if (window != gauge_text_port) {
      BeginUpdate(window);
      redraw_port(window,game);
      UnloadSeg(redraw_port);
      EndUpdate(window);
    }
    else {
      redraw_port(window,game);
      UnloadSeg(redraw_port);
      BeginUpdate(window);
      EndUpdate(window);
    }
    if (FreeMem() < 10000) {
      PurgeMem(0x800000L);
      CompactMem(0x800000L);
    }
    break;

  default:
    break;
  }
}
