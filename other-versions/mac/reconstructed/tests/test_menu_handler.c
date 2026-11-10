#include <assert.h>
#include "gato.h"

static short disabled_items[16], disable_count;
static MenuHandle disabled_menus[16];
static short enabled_items[16], enable_count;
static short checked_item, check_count;
static Boolean checked_value;
static short hilite_count, hilite_value, unload_count;
static short redraw_all_count, redraw_port_count;
static GrafPtr redrawn_ports[16];
static short selected_count, begin_count, end_count;
static WindowPtr selected_windows[8], begun_windows[8], ended_windows[8];
static short save_slot, start_count, started_mission;
static bool save_result;
static long tick_value;
static short page_count;
static char *page_text;
static bool page_wrap, page_morse;
static short edit_mission_number, edit_ships_count, edited_mission_number;
static sbyte edit_result, edited_ship_count;
static short background_count, fill_count;
static Rect filled_rect;
static const byte *fill_pattern;
static GrafPtr set_port;
static short sys_edit_command;

static long menu_command(short menu,short item)
{ return (long)menu << 16 | (unsigned short)item; }

static void reset_calls(void)
{
  disable_count = enable_count = check_count = hilite_count = 0;
  unload_count = redraw_all_count = redraw_port_count = 0;
  selected_count = begin_count = end_count = 0;
  save_slot = start_count = page_count = 0;
  edit_mission_number = edit_ships_count = 0;
  background_count = fill_count = 0;
  sys_edit_command = -1;
  set_port = 0;
  save_result = false;
  edit_result = 0;
}

void DisableItem(MenuHandle menu,short item)
{ disabled_menus[disable_count] = menu; disabled_items[disable_count++] = item; }
void EnableItem(MenuHandle menu,short item)
{ (void)menu; enabled_items[enable_count++] = item; }
void CheckItem(MenuHandle menu,short item,Boolean checked)
{ (void)menu; checked_item = item; checked_value = checked; ++check_count; }
void HiliteMenu(short menu) { hilite_value = menu; ++hilite_count; }
void UnloadSeg(ProcPtr routine) { (void)routine; ++unload_count; }
void PurgeMem(MacLong amount) { assert(amount == 0x800000L); }
MacLong CompactMem(MacLong amount) { assert(amount == 0x800000L); return amount; }
void SelectWindow(WindowPtr window) { selected_windows[selected_count++] = window; }
void BeginUpdate(WindowPtr window) { begun_windows[begin_count++] = window; }
void EndUpdate(WindowPtr window) { ended_windows[end_count++] = window; }
void SetPort(GrafPtr port) { set_port = port; }
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{ rect->left = left; rect->top = top; rect->right = right; rect->bottom = bottom; }
void FillRect(const Rect *rect,const Pattern pattern)
{ filled_rect = *rect; fill_pattern = pattern; ++fill_count; }
long TickCount(void) { return tick_value; }
Boolean SysEdit(short command) { sys_edit_command = command; return false; }
void GetItem(MenuHandle menu,short item,char *text)
{ (void)menu; (void)item; text[0] = 0; }
short OpenDeskAcc(char *name) { (void)name; return 0; }
void DrawMenuBar(void) {}

bool save_load_dialog(GameState *game,short slot)
{ (void)game; save_slot = slot; return save_result; }
void redraw_all(GameState *game) { (void)game; ++redraw_all_count; }
void redraw_port(GrafPtr port,GameState *game)
{ (void)game; redrawn_ports[redraw_port_count++] = port; }
void start_mission(GameState *game,short mission)
{ (void)game; started_mission = mission; ++start_count; }
void radio_message_page(char *text,bool wrap,bool morse)
{ page_text = text; page_wrap = wrap; page_morse = morse; ++page_count; }
sbyte edit_mission_dialog(GameState *game,short mission)
{ (void)game; edit_mission_number = mission; return edit_result; }
void edit_mission_ships(GameState *game,sbyte count,short mission)
{ (void)game; edited_ship_count = count; edited_mission_number = mission; ++edit_ships_count; }
void draw_view_background(GameState *game) { (void)game; ++background_count; }

void about_dialog(void) {}
bool confirm_new_game(GameState *game) { (void)game; return false; }
bool loadout_dialog(GameState *game) { (void)game; return false; }
void draw_torpedo_count(TubePanel *panel) { (void)panel; }
void draw_mines_left(Sub *sub) { (void)sub; }
void quit_dialog(void) {}
void sonar_report(GameState *game) { (void)game; }
void xo_report(GameState *game) { (void)game; }
void show_target_book(void) {}
void mission_time_alert(GameState *game) { (void)game; }
void show_captains_log(byte *log) { (void)log; }
void show_growlers_flag(void) {}
bool level_dialog(void) { return false; }
bool sub_settings_dialog(void) { return false; }
bool ship_settings_dialog(GameState *game) { (void)game; return false; }
bool extra_missions_dialog(GameState *game) { (void)game; return false; }
void show_history(void) {}
void show_shortcuts(void) {}
void send_radio_message_dialog(void) {}
void radio_for_help(GameState *game) { (void)game; }

int main(void)
{
  GameState game = {0};
  static char ports[5];

  chart_port = (GrafPtr)&ports[0]; panel_port = (GrafPtr)&ports[1];
  gauge_port = (GrafPtr)&ports[2]; mini_chart_port = (GrafPtr)&ports[3];
  view_port = (GrafPtr)&ports[4];

  reset_calls(); save_result = true;
  handle_menu_command(menu_command(MENU_GAME,5),&game);
  assert(save_slot == 3 && redraw_all_count == 1);
  assert(unload_count == 2 && hilite_count == 1 && hilite_value == 0);

  reset_calls(); handle_menu_command(menu_command(MENU_SUSPEND,1),&game);
  assert(game_status.suspended == true && disable_count == 1);
  assert(disabled_menus[0] == game_menu && disabled_items[0] == 1);
  assert(enable_count == 1 && enabled_items[0] == 2);

  reset_calls(); game_status.sound_on = false;
  handle_menu_command(menu_command(MENU_SETTINGS,2),&game);
  assert(game_status.sound_on == true && check_count == 1);
  assert(checked_item == 2 && checked_value == true);

  reset_calls(); periscope_mode = false; map_mode = false;
  handle_menu_command(menu_command(MENU_SETTINGS,4),&game);
  assert(game_status.daytime == true && background_count == 0);
  assert(fill_count == 1 && set_port == view_port);
  assert(filled_rect.right == 510 && filled_rect.bottom == 69);
  assert(fill_pattern == white_pattern);

  reset_calls(); periscope_mode = true; map_mode = false;
  handle_menu_command(menu_command(MENU_SETTINGS,5),&game);
  assert(game_status.daytime == false && background_count == 2 && fill_count == 0);

  reset_calls(); tick_value = 59; game_status.level = 6;
  handle_menu_command(menu_command(MENU_MISSION,1),&game);
  assert(start_count == 1 && started_mission == 30);

  reset_calls(); game.sub.mission.orders[0] = 'O';
  handle_menu_command(menu_command(MENU_MISSION,2),&game);
  assert(page_count == 1 && page_text == game.sub.mission.orders);
  assert(page_wrap == true && page_morse == false);

  reset_calls(); edit_result = 3;
  handle_menu_command(menu_command(MENU_MISSION,7),&game);
  assert(edit_mission_number == 14 && edit_ships_count == 1);
  assert(edited_ship_count == 3 && edited_mission_number == 14);
  assert(selected_count == 2 && selected_windows[0] == chart_port);
  assert(selected_windows[1] == panel_port);
  assert(begin_count == 3 && end_count == 3 && redraw_port_count == 5);
  assert(map_mode == true && periscope_mode == false);

  reset_calls(); handle_menu_command(menu_command(MENU_EDIT,4),&game);
  assert(sys_edit_command == 3);

  reset_calls(); game_status.time_scale = 10; game_status.rapid_sub = false;
  handle_menu_command(menu_command(MENU_SPECIAL,1),&game);
  assert(game_status.time_scale == 1 && game_status.rapid_sub == true);
  assert(checked_item == 1 && checked_value == true);
  return 0;
}
