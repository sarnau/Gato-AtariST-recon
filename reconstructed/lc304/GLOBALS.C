/*
 * globals.c - Gato program-owned global storage
 *
 * Initial values are reconstructed from the data image in GATO.PRG.
 * Lattice C, GEM, and TOS runtime globals remain provided by their official
 * libraries and are only declared in gato.h.
 *
 * Globals that only one function uses are static variables in that function
 * instead, each with its address in the original as a comment (radar_last_tick
 * stays here: the lock-step harness writes it, at its address in GATO.MAP).
 */

#include <GATO.H>

typedef char check_MissionHeader[(sizeof(MissionHeader) == 264) ? 1 : -1];
typedef char check_ShipSlot[(sizeof(ShipSlot) == 242) ? 1 : -1];
typedef char check_Sub[(sizeof(Sub) == 3416) ? 1 : -1];
typedef char check_GameState[(sizeof(GameState) == 3658) ? 1 : -1];

/*
 * Heap size for malloc. The original's start-up and Lattice C 3.04's c.o
 * follow the same rules: _heap_size/_MNEED bytes for malloc (0 = all free
 * memory minus 4 KB, negative = all free memory minus that much), with the
 * 2,048-byte stack (_stack_size/_STACK) just above the heap; the rest of the
 * TPA goes back to TOS, where AES allocates GATORSC.RSC.
 *
 * The original asks for 275,000 bytes. Its start-up allocations take
 * 242,960 of them and leave 32,040 free. Lattice 3.04's malloc re-uses fewer
 * of the blocks freed at start-up (load_gex_picture's 10,000-byte buffers),
 * and the same requests take 271,260 bytes from the pool. With 275,000 that
 * left 3,740 free, and Special > History's malloc(3,786) returned NULL
 * (bus error at address 0 in show_text_page).
 *
 * The size is also chosen so that the program's memory ends where the
 * original's does, at the same address on the same machine: the rebuild's
 * code is smaller, so 287,612 bytes here end exactly where the original's
 * 275,000 do. AES then loads GATORSC.RSC at the same address ($74472 under
 * TOS 1.04 with 1 MB), and that matters: after OK, Settings > Ships walks
 * past the end of its tree into the resource's own load address and reads
 * its low word as an object number. At $74472 that is harmless; with 303,300
 * the resource sat at $781A2, the number was negative, and OK crashed the
 * rebuild (bus error reading $ffff0008).
 *
 * 287,612 leaves 16,352 bytes free after start-up (the original: 32,040).
 * That covers History's buffer and the stack, which in both programs runs
 * about 1,800 bytes past its 2,048 into the free top of the heap.
 */
int _MNEED = 287612;

UpdateRequest update_pending;
MenuId menu_game = MENU_GAME;
MenuId menu_reports = MENU_REPORTS;
MenuId menu_settings = MENU_SETTINGS;
MenuId menu_mission = MENU_MISSION;
MenuId menu_special = MENU_SPECIAL;
Rect port_rects[9] = {
    {11,0,74,247},
    {11,248,74,385},
    {11,386,74,639},
    {75,0,139,639},
    {140,0,199,639},
    {11,248,140,639},
    {75,0,139,639},
    {75,0,140,247},
    {70,248,199,639}
};
MapScreen g_map_mode = MAIN_SCREEN;
ViewKind g_periscope_mode = VIEW_PERISCOPE;

short phys_handle;
short vdi_handle;
CursorState cursor_state;
short psg_mixer;
short level_choice;
MouseLatch mouse_latch;
QDGlobals *qd;
GrafPort *screen_port;
MFDB screen_mfdb;
MFDB menu_save_mfdb;
Menu menus[9];
int menu_count;
MenuId menu_hit_menu;
int menu_hit_item;
short saved_palette[16];
short dlg_x;
short dlg_y;
short dlg_h;
short dlg_w;
OBJECT *dlg_tree;
SubCondition g_condition;
GameStatus g_status;
MissionProgress g_progress;
ShipSettings g_ship_settings;
int g_ship_dt;
int g_dt;
int g_last_tick;
int g_dt_ticks;
int radar_last_tick;
SubSettings g_sub_settings;
Rect island_rects[12];
short g_name_used[SHIP_NAME_COUNT];
short g_date;
MFDB pic_main_screen;
MFDB pic_map_screen;
MFDB back_screen;
Rect panel_zones[PANEL_ZONE_COUNT];
Rect island_chart_rects[12];
int island_quadrants[12];
GrafPort *port_instruments;
GrafPort *port_minichart;
GrafPort *port_damage;
GrafPort *port_view;
GrafPort *port_panel;
GrafPort *port_map;
GrafPort *port_mine_control;
Rect tube_rects[11];
Rect stern_doors_rect;
Rect bow_doors_rect;
short sin_table[91];
Rect helm_up_rect;
Rect helm_left_rect;
Rect helm_right_rect;
Rect helm_down_rect;
Rect helm_centre_rect;
Rect helm_left_lit;
Rect helm_right_lit;
Rect helm_up_lit;
Rect helm_down_lit;
Rect helm_centre_lit;
Rect lamp_lit;
Rect power_button_lit;
Rect door_button_lit;
Rect helm_left_unlit;
Rect helm_right_unlit;
Rect helm_up_unlit;
Rect helm_down_unlit;
Rect helm_centre_unlit;
Rect lamp_unlit;
Rect power_button_unlit;
Rect door_button_unlit;
Rect helm_left_pos;
Rect helm_right_pos;
Rect helm_up_pos;
Rect helm_down_pos;
Rect helm_centre_pos;
Picture chart_pictures[CHART_PICTURE_COUNT];
Picture view_pictures[VIEW_PICTURE_COUNT];
Picture pic_cracked_gauge;
Picture pic_cracked_view;
Rect mine_rects[11];
Rect chart_number_rect;
Rect mines_left_rect;
void *phys_screen;
int view_distance[10];
long view_bearing[10];
ViewPicture view_object[10];
int view_count;
char easter_egg_text[26];
