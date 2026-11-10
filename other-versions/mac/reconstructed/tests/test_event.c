#include <assert.h>
#include <stdio.h>

#include "gato.h"

enum CallCode {
  CALL_BEGIN = 1,
  CALL_REDRAW,
  CALL_UNLOAD,
  CALL_END
};

static EventRecord next_event;
static Boolean event_available;
static short requested_mask;
static MacLong menu_result;
static MacLong selected_menu_result;
static short window_part;
static WindowPtr found_window;
static GrafPtr selected_port;
static int menu_calls;
static MacLong handled_menu;
static GameState *handled_game;
static int key_calls;
static char handled_key;
static int content_calls;
static EventRecord *content_event;
static int system_clicks;
static int calls[8];
static int call_count;
static MacLong free_memory;
static int purge_count;
static int compact_count;

Boolean GetNextEvent(short mask,EventRecord *event)
{
  requested_mask = mask;
  if (event_available)
    *event = next_event;
  return event_available;
}
MacLong MenuKey(short key) { (void)key; return menu_result; }
MacLong MenuSelect(Point point) { (void)point; return selected_menu_result; }
short FindWindow(Point point,WindowPtr *window)
{ (void)point; *window = found_window; return window_part; }
void SystemClick(EventRecord *event,WindowPtr window)
{ (void)event; (void)window; system_clicks++; }
void SetPort(GrafPtr port) { selected_port = port; }
void handle_menu_command(int hit,GameState *game)
{ menu_calls++; handled_menu = hit; handled_game = game; }
void handle_game_key(GameState *game,char key)
{ key_calls++; handled_game = game; handled_key = key; }
void handle_content_click(WindowPtr window,GameState *game,EventRecord *event)
{ (void)window; content_calls++; handled_game = game; content_event = event; }
void BeginUpdate(WindowPtr window) { (void)window; calls[call_count++] = CALL_BEGIN; }
void redraw_port(GrafPtr port,GameState *game)
{ (void)port; handled_game = game; calls[call_count++] = CALL_REDRAW; }
void UnloadSeg(ProcPtr routine)
{ (void)routine; calls[call_count++] = CALL_UNLOAD; }
void EndUpdate(WindowPtr window) { (void)window; calls[call_count++] = CALL_END; }
MacLong FreeMem(void) { return free_memory; }
void PurgeMem(MacLong bytes) { assert(bytes == 0x800000L); purge_count++; }
MacLong CompactMem(MacLong bytes)
{ assert(bytes == 0x800000L); compact_count++; return 0; }

static void reset_calls(void)
{
  requested_mask = 0;
  selected_port = 0;
  menu_calls = 0;
  handled_menu = 0;
  handled_game = 0;
  key_calls = 0;
  handled_key = 0;
  content_calls = 0;
  content_event = 0;
  system_clicks = 0;
  call_count = 0;
  free_memory = 20000;
  purge_count = 0;
  compact_count = 0;
}

int main(void)
{
  static int32 guard_clock;
  static const GameState empty_game;
  GameState game;

  game = empty_game;
  gauge_port = (GrafPtr)(unsigned long)0x1000;
  gauge_text_port = (GrafPtr)(unsigned long)0x2000;
  found_window = (WindowPtr)(unsigned long)0x3000;
  copy_protection_clock = &guard_clock;
  copy_protection_failed = 0;

  reset_calls();
  event_available = false;
  handle_event(&game);
  assert(requested_mask == MAC_EVERY_EVENT && key_calls == 0);

  reset_calls();
  event_available = true;
  next_event.what = MAC_KEY_DOWN;
  next_event.message = 'x';
  next_event.modifiers = 0;
  copy_protection_failed = 0xff;
  guard_clock = 5283;
  handle_event(&game);
  assert(key_calls == 0);

  reset_calls();
  copy_protection_failed = 0;
  next_event.what = MAC_KEY_DOWN;
  next_event.message = 'g';
  next_event.modifiers = 0;
  game_status.suspended = false;
  handle_event(&game);
  assert(key_calls == 1 && handled_key == 'g' && handled_game == &game);
  assert(selected_port == gauge_port);
  assert(call_count == 1 && calls[0] == CALL_UNLOAD);

  reset_calls();
  next_event.what = MAC_AUTO_KEY;
  next_event.message = 'a';
  next_event.modifiers = MAC_COMMAND_KEY;
  menu_result = 0x12345678L;
  handle_event(&game);
  assert(menu_calls == 1 && handled_menu == 0x12345678L);
  assert(call_count == 1 && calls[0] == CALL_UNLOAD);

  reset_calls();
  next_event.what = MAC_MOUSE_DOWN;
  window_part = MAC_IN_MENU_BAR;
  selected_menu_result = 0x76543210L;
  handle_event(&game);
  assert(menu_calls == 1 && handled_menu == 0x76543210L);

  reset_calls();
  window_part = MAC_IN_SYSTEM_WINDOW;
  handle_event(&game);
  assert(system_clicks == 1);

  reset_calls();
  window_part = MAC_IN_CONTENT;
  game_status.suspended = false;
  handle_event(&game);
  assert(content_calls == 1 && selected_port == found_window);
  assert(content_event != 0 && handled_game == &game);

  reset_calls();
  game_status.suspended = true;
  handle_event(&game);
  assert(content_calls == 0);
  game_status.suspended = false;

  reset_calls();
  next_event.what = MAC_UPDATE_EVENT;
  next_event.message = (MacLong)(unsigned long)found_window;
  handle_event(&game);
  assert(call_count == 4);
  assert(calls[0] == CALL_BEGIN && calls[1] == CALL_REDRAW);
  assert(calls[2] == CALL_UNLOAD && calls[3] == CALL_END);

  reset_calls();
  next_event.message = (MacLong)(unsigned long)gauge_text_port;
  free_memory = 9999;
  handle_event(&game);
  assert(call_count == 4);
  assert(calls[0] == CALL_REDRAW && calls[1] == CALL_UNLOAD);
  assert(calls[2] == CALL_BEGIN && calls[3] == CALL_END);
  assert(purge_count == 1 && compact_count == 1);

  puts("Mac event-dispatch tests passed");
  return 0;
}
