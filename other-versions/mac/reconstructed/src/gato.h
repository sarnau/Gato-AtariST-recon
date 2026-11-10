/* Types recovered from Macintosh Gato 1.3. */
#ifndef GATO_H
#define GATO_H

#include "mac_toolbox.h"
#include "core.h"

typedef unsigned char byte;
typedef signed char sbyte;
typedef unsigned char bool;

/* Every embedded sound starts with a big-endian byte count followed by that
 * many Sound Driver command bytes.  Named fixed-size array types preserve the
 * exact linked sizes while documenting the common record format. */
typedef byte SoundRecord16[16];
typedef byte SoundRecord22[22];
typedef byte SoundRecord226[226];
typedef byte SoundRecord264[264];
typedef byte SoundRecord520[520];

/* Consulair Mac C uses a 32-bit int by default, a 16-bit short, and a 32-bit
 * long.  Keep serialized widths explicit so the layouts remain portable. */
#if defined(__GNUC__) || defined(__clang__)
typedef signed int int32;
typedef unsigned int uint32;
#else
typedef signed long int32;
typedef unsigned long uint32;
#endif

#ifndef true
#define true 0xff
#define false 0
#endif

enum MissionCategoryValue {
  MISSION_DESTROY = 1,
  MISSION_RESCUE = 2,
  MISSION_MINE = 3
};
typedef byte MissionCategory;

enum ShipClassValue {
  PT_BOAT = 0,
  DESTROYER = 1,
  FREIGHTER = 2,
  TROOP_CARRIER = 3,
  TANKER = 4,
  SUB_TENDER = 5
};
typedef byte ShipClass;

enum ShipArmamentValue {
  SHIP_UNARMED = 0,
  SHIP_ARMED = 0xff
};
typedef byte ShipArmament;
typedef int32 ShipName;

enum TubeDoorsValue { DOORS_CLOSED = 0, DOORS_OPEN = 0xff };
typedef byte TubeDoors;
enum TubeActiveValue { TUBE_IDLE = 0, TUBE_FIRED = 0xff };
typedef byte TubeActive;
enum TubeLoadValue { LOAD_TORPEDO = 0, LOAD_MINE = 1 };
typedef byte TubeLoad;
typedef enum MinePanelControl {
  MINE_CONTROL_TUBE_UP = 0,
  MINE_CONTROL_TUBE_DOWN = 1,
  MINE_CONTROL_DELAY_UP = 2,
  MINE_CONTROL_DELAY_DOWN = 3,
  MINE_CONTROL_LOAD = 4,
  MINE_CONTROL_COUNT = 5
} MinePanelControl;
enum PeriscopeStateValue { PERISCOPE_DOWN = 0, PERISCOPE_UP = 0xff };
typedef byte PeriscopeState;
enum PeriscopeDirectionValue {
  LOOK_AHEAD = 0, LOOK_STARBOARD = 1, LOOK_ASTERN = 2, LOOK_PORT = 3
};
typedef byte PeriscopeDirection;
enum DivePlanesValue { PLANES_UP = -1, PLANES_CENTRE = 0, PLANES_DOWN = 1 };
typedef sbyte DivePlanes;
enum RudderValue { RUDDER_LEFT = -1, RUDDER_CENTRE = 0, RUDDER_RIGHT = 1 };
typedef sbyte Rudder;
enum PropulsionValue { PROP_ELECTRIC = 0, PROP_OFF = 1, PROP_DIESEL = 2 };
typedef byte Propulsion;
enum RadarPowerValue { RADAR_OFF = 0, RADAR_ON = 0xff };
typedef byte RadarPower;
enum FlashKindValue { FLASH_OFF = 1, FLASH_ON = 0xff };
typedef byte FlashKind;
enum DamageSystemValue {
  SYS_PERISCOPE = 0, SYS_CONTROL_ROOM = 1, SYS_RADAR = 2,
  SYS_SPEED_GAUGE = 3, SYS_DEPTH_GAUGE = 4, SYS_HEADING_GAUGE = 5,
  SYS_AFT_TORPEDO = 6, SYS_FORWARD_TORPEDO = 7, SYS_RADIO = 8,
  SYS_FUEL_TANK = 9, SYS_BATTERY = 10, SYS_ENGINE_ROOM = 11,
  SYS_RUDDER = 12, SYS_DIVE_PLANES = 13
};
typedef byte DamageSystem;
#define DAMAGE_SYSTEM_COUNT 14
enum DamageStateValue { SYSTEM_INTACT = 0, SYSTEM_DAMAGED = 0xff };
typedef byte DamageState;
enum HitResultValue { HIT_DAMAGED = 0, HIT_SUNK = 0xff };
typedef byte HitResult;
enum SubStatusValue { SUB_LOST = 0, SUB_AFLOAT = 3 };
typedef byte SubStatus;
enum TaskStateValue { TASK_IN_PROGRESS = 0, TASK_DONE = 0xff };
typedef byte TaskState;

typedef enum PanelClickZone {
  PANEL_ZONE_TORPEDO = 0,
  PANEL_ZONE_THROTTLE = 1,
  PANEL_ZONE_HELM = 2,
  PANEL_ZONE_PERISCOPE = 3,
  PANEL_ZONE_POWER = 4
} PanelClickZone;
#define PANEL_CLICK_ZONE_COUNT 5

typedef enum MenuCommandId {
  MENU_APPLE = 200,
  MENU_GAME = 201,
  MENU_EDIT = 202,
  MENU_SUSPEND = 203,
  MENU_REPORTS = 204,
  MENU_SETTINGS = 205,
  MENU_MISSION = 206,
  MENU_SPECIAL = 207
} MenuCommandId;

/* IDs verified directly against the decoded DLOG/DITL and PICT resources. */
typedef enum DialogResourceId {
  DIALOG_ABOUT = 257,
  DIALOG_LEVEL = 301,
  DIALOG_CAPTAINS_LOG = 2001,
  DIALOG_XO_REPORT = 2002,
  DIALOG_SONAR_REPORT = 2004,
  DIALOG_HISTORY_FIRST = 2020,
  DIALOG_RADIO = 2300,
  DIALOG_SAVE_LOAD = 5000,
  DIALOG_NEW_GAME = 5001,
  DIALOG_QUIT = 5003,
  DIALOG_MISSION_EDITOR = 5010,
  DIALOG_SUB_SETTINGS = 5110,
  DIALOG_SHIP_SETTINGS = 5210,
  DIALOG_MISSION_TIME = 5310,
  DIALOG_GROWLERS_FLAG = 5410,
  DIALOG_LOADOUT = 5510,
  DIALOG_EXTRA_MISSIONS = 5610,
  DIALOG_SHIP_EDITOR = 5710,
  DIALOG_ALERT = 7000
} DialogResourceId;

typedef enum PictureResourceId {
  PICTURE_RADAR = 1,
  PICTURE_DAMAGE_WINDOW = 3,
  PICTURE_LEFT_PERISCOPE_PANEL = 4,
  PICTURE_RIGHT_PERISCOPE_PANEL = 5,
  PICTURE_LEFT_INSTRUMENT_PANEL = 6,
  PICTURE_RIGHT_INSTRUMENT_PANEL = 7,
  PICTURE_SPECTRUM_HOLOBYTE = 20,
  PICTURE_PRESENTS = 21,
  PICTURE_GATO_TITLE = 22,
  PICTURE_MINE_WINDOW = 32,
  PICTURE_THROTTLE_HANDLE = 91,
  PICTURE_THROTTLE_BACKGROUND = 92,
  PICTURE_PERISCOPE_DOWN = 93,
  PICTURE_PERISCOPE_UP = 94,
  PICTURE_OXYGEN_MARKER = 95,
  PICTURE_PERISCOPE_FORWARD = 96,
  PICTURE_PERISCOPE_RIGHT = 97,
  PICTURE_PERISCOPE_AFT = 98,
  PICTURE_PERISCOPE_LEFT = 99,
  PICTURE_CHART_QUADRANT_BASE = 400,
  PICTURE_CRACKED_GAUGE = 1111,
  PICTURE_CRACKED_PERISCOPE = 1112,
  PICTURE_SHORTCUTS = 1113,
  PICTURE_PT_BOAT_BASE = 2000,
  PICTURE_DESTROYER_BASE = 2100,
  PICTURE_FREIGHTER_BASE = 2200,
  PICTURE_TROOP_CARRIER_BASE = 2300,
  PICTURE_TANKER_BASE = 2400,
  PICTURE_SUB_TENDER_BASE = 2500
} PictureResourceId;

enum MacControlHiliteValue {
  MAC_CONTROL_ACTIVE = 0,
  MAC_CONTROL_INACTIVE = 255
};

#define SHIP_NAME_COUNT 89
#define WAYPOINT_COUNT 20

/* Consulair Mac C aligns long values on two-byte boundaries. */
#if defined(__GNUC__) || defined(__clang__)
#pragma pack(push, 2)
#endif

typedef struct MissionHeader {
  char orders[256];
  byte required;
  bool accomplished;
  MissionCategory category;
  byte padding_103;
  byte target_quadrant;
  byte hours;
  byte ship_count;
  byte padding_107;
} MissionHeader;

typedef struct MineSlot {
  int32 timer;
  int32 x10;
  int32 y10;
} MineSlot;

typedef struct TubeSlot {
  TubeActive active;
  TubeLoad load;
  short x10;
  short y10;
  int32 mine_delay;
  int32 heading;
  int32 run_time;
  int32 x;
  int32 y;
  Rect rect;
  short text_y;
  short text_x;
} TubeSlot;

typedef struct TubePanel {
  TubeDoors stern_open;
  TubeDoors bow_open;
  int32 torpedoes;
  TubeSlot tubes[11];
  short torpedo_text_y;
  short torpedo_text_x;
  Rect stern_door_lamp;
  Rect bow_door_lamp;
  Rect torpedo_count_rect;
} TubePanel;

typedef struct Dial {
  int32 needle_value;
  int32 shown_value;
  int32 max;
  int32 needle_length;
  int32 value;
  short y;
  short x;
  short text_y;
  short text_x;
  Rect text_rect;
  byte opaque_024[2];
} Dial;

typedef struct Periscope {
  Rect button;
  PeriscopeState up;
  PeriscopeDirection direction;
} Periscope;

typedef struct Throttle {
  sbyte setting;
  sbyte shown;
} Throttle;

typedef struct Helm {
  DivePlanes dive_planes;
  Rudder rudder;
  Rect centered_lamp;
} Helm;

typedef struct LevelGauge {
  int32 value;
  int32 shown_value;
  int32 low_level;
  Rect bar_rect;
  Rect lamp_rect;
  short text_y;
  short text_x;
} LevelGauge;

typedef struct OxygenGauge {
  int32 value;
  int32 shown_value;
  Rect lamp_rect;
} OxygenGauge;

typedef struct PowerPanel {
  Rect buttons[3];
  byte opaque_018[8];
  Propulsion mode;
  byte opaque_021;
} PowerPanel;

typedef struct Flash {
  FlashKind kind;
  byte count;
  Rect rect;
} Flash;

typedef struct ShipSlot {
  byte next_waypoint;
  byte opaque_001[30];
  sbyte hit_points;
  byte waypoint_count;
  byte loop_waypoint;
  int32 waypoint_x[21];
  int32 waypoint_y[21];
  int32 x;
  int32 y;
  byte opaque_0d2[8];
  int32 course;
  short x10;
  short y10;
  short echo_x;
  short echo_y;
  short echo_timer;
  ShipClass ship_class;
  ShipArmament armed;
  ShipName name_index;
  int32 speed;
} ShipSlot;

typedef struct Sub {
  sbyte mines;
  byte next_mine_slot;
  byte padding_002[8];
  Rect selected_tube_up_button;
  Rect selected_tube_down_button;
  Rect mine_delay_up_button;
  Rect mine_delay_down_button;
  Rect mine_ready_lamp;
  Rect selected_tube_rect;
  Rect mine_delay_rect;
  Rect mines_left_rect;
  MineSlot laid_mines[11];
  Point mines_left_position;
  Point mine_delay_position;
  Point selected_tube_position;
  int32 selected_tube;
  TubePanel tube_panel;
  Dial depth;
  Dial speed;
  Dial heading;
  Periscope periscope;
  Throttle throttle;
  Helm helm;
  int32 radar_angle;
  int32 radar_drawn_angle;
  RadarPower radar_on;
  byte opaque_333;
  LevelGauge battery;
  LevelGauge fuel;
  OxygenGauge oxygen;
  int32 x;
  int32 y;
  byte padding_38c[4];
  short x10;
  short y10;
  PowerPanel power;
  Flash power_flash;
  Flash damage_flash;
  MissionHeader mission;
  byte captains_log[4];
  ShipSlot ships[9];
} Sub;

typedef struct GameState {
  ShipSlot legacy_ship_record;
  Sub sub;
} GameState;

typedef struct DateTimeRec {
  short year;
  short month;
  short day;
  short hour;
  short minute;
  short second;
  short day_of_week;
} DateTimeRec;

typedef struct SubSettings {
  sbyte acceleration;
  sbyte turn_rate;
  sbyte dive_rate;
  sbyte battery;
  sbyte fuel;
  sbyte oxygen;
  sbyte torpedo_speed;
  sbyte diesel_depth;
  sbyte unused_008;
  sbyte hull_strength;
  sbyte unused_00a;
} SubSettings;

typedef struct SubCondition {
  int32 hull_damage;
  int32 pressure_strain;
  int32 mine_slots_used;
  int32 unused[7];
} SubCondition;

typedef struct ShipSettings {
  sbyte turn_rate;
  sbyte cruise_speed;
  byte battle_speed[5];
  byte aggressive[5];
  byte hull_hardness[5];
  byte padding_011;
} ShipSettings;

typedef struct MissionProgress {
  int32 mission_clock;
  int32 destroy_done;
  int32 rescue_done;
  int32 mine_done;
  int32 mission_count;
  int32 tender_alert;
  TaskState task_done;
  byte padding_019;
} MissionProgress;

typedef struct GameStatus {
  int32 alarm_cooldown;
  int32 detection;
  int32 attack_cooldown;
  int32 last_known_x;
  int32 last_known_y;
  int32 last_known_depth;
  int32 horizon_y;
  byte rapid_sub;
  byte sound_on;
  byte daytime;
  byte suspended;
  byte menus_enabled;
  sbyte time_scale;
  byte level;
  byte tender_visit;
  bool aground;
  SubStatus sub_afloat;
  DamageState damaged_systems[14];
} GameStatus;

extern GrafPtr chart_port;
extern GrafPtr panel_port;
extern GrafPtr mini_chart_port;
extern GrafPtr view_port;
extern GrafPtr periscope_port;
extern SubSettings sub_settings;
extern Pattern black_pattern;
extern Pattern gray_pattern;
extern Pattern white_pattern;
extern Pattern chart_border_pattern;
extern GrafPtr gauge_port;
extern GrafPtr gauge_text_port;
extern GrafPtr damage_port;
extern long delta_ticks;
extern long mission_delta_ticks;
extern long last_tick;
extern long radar_delta_ticks;
extern long radar_tick;
extern long last_radar_tick;
extern SubCondition sub_condition;
extern GameStatus game_status;
extern ShipSettings ship_settings;
extern MissionProgress mission_progress;
extern bool map_mode;
extern bool periscope_mode;
extern WindowPtr view_window;
extern RgnHandle shoal_region;
extern RgnHandle land_region;
extern RgnHandle island_core_region;
extern RgnHandle rudder_left_region;
extern RgnHandle rudder_right_region;
extern RgnHandle dive_up_region;
extern RgnHandle dive_down_region;
extern RgnHandle periscope_clip_region;
extern RgnHandle periscope_direction_regions[4];
extern short ship_name_usage[SHIP_NAME_COUNT];
extern MenuHandle menus[8];
#define game_menu menus[3]
#define reports_menu menus[4]
#define settings_menu menus[5]
#define mission_menu menus[6]
#define special_menu menus[7]
extern Rect view_rect;
extern Rect panel_bounds;
extern Rect view_bounds;
extern Rect chart_bounds;
extern Rect gauge_bounds;
extern Rect periscope_bounds;
extern Rect damage_bounds;
extern Rect mini_chart_bounds;
extern Rect gauge_text_bounds;
extern int32 copy_protection_failed;
extern volatile int32 *copy_protection_clock;
extern volatile sbyte *copy_protection_footprint;
extern volatile sbyte *sound_hardware_status;
extern Rect panel_zones[PANEL_CLICK_ZONE_COUNT];
extern long chart_picture_ids[12];
extern Rect chart_picture_rects[12];
extern Rect chart_proximity_rects[12];
extern byte chart_quadrant_available[21];
extern BitMap periscope_bitmap;
extern byte periscope_bitmap_data[4480];
extern bool periscope_view_dirty;
extern SoundRecord16 snd_damage;
extern SoundRecord16 snd_radar_echo;
extern SoundRecord22 snd_alarm;
extern SoundRecord16 snd_morse_dot;
extern SoundRecord16 snd_sub_lost;
extern SoundRecord520 snd_ship_explosion;
extern SoundRecord264 snd_depth_charge;
extern SoundRecord264 snd_gunfire;
extern SoundRecord16 snd_morse_dash;
extern byte morse_table[43];
extern SoundRecord226 snd_dive_warning;
extern SoundRecord16 snd_torpedo_door;
extern SoundRecord264 snd_torpedo_launch;

#if defined(__GNUC__) || defined(__clang__)
#pragma pack(pop)
#endif

void mission_editor_select_category(MissionHeader *mission,int dialog_item);
void mission_editor_select_quadrant(MissionHeader *mission,int dialog_item);
void mission_editor_select_ship_count(MissionHeader *mission,int dialog_item);
void mission_editor_select_required(MissionHeader *mission,int dialog_item);
void mission_editor_select_time_limit(MissionHeader *mission,int dialog_item);
void update_mission_editor_controls(MissionHeader *mission,DialogPtr dialog);
void set_dialog_text(DialogPtr dialog,short item,char *text);
void get_dialog_text(DialogPtr dialog,short item,char *text);
void set_dialog_control_hilite(DialogPtr dialog,short item,
                               short hilite_state);
void ship_editor_begin_ship(ShipSlot *ship);
bool ship_editor_add_waypoint(ShipSlot *ship,Point chart_point);
void ship_editor_loop_from_last_waypoint(ShipSlot *ship);
void ship_editor_select_class(ShipSlot *ship,int dialog_item);
bool ship_editor_can_save(const ShipSlot *ship);
void handle_ship_route_click(ShipSlot *ship,EventRecord *event,
                             sbyte *current_ship,DialogPtr dialog);
bool handle_ship_editor_dialog_event(ShipSlot *ship,EventRecord *event,
                                     sbyte *current_ship,DialogPtr dialog,
                                     sbyte ship_count,short mission_number);
short run_copy_protection_check(void);
bool sound_hardware_unavailable(void);

char *CtoPStr(char *text);
char *PtoCStr(char *text);
void copy_rect(const Rect *source,Rect *destination);
void delay_ticks(long delay);
short isin(short degrees);
long long_abs(long value);
int distance(short x1,short y1,short x2,short y2);
short course_to(short x1,short y1,short x2,short y2);
void reverse_string(char *text);
void integer_to_string(int value,char *buffer);
int strlen(const char *text);
void strcpy(char *destination,const char *source);
void strcat(char *destination,const char *source);
unsigned int extract_bit_field(byte value,int end_bit,int width);
char to_upper_ascii(char character);
bool is_ascii_alphanumeric(char character);
short fs_open(char *name,short volume_ref,short *file_ref);
short fs_read(short file_ref,unsigned long count,void *buffer);
short fs_write(short file_ref,unsigned long count,void *buffer);
short fs_close(short file_ref);
short set_file_position(short file_ref,short position_mode,long offset);
void save_game(GameState *game,short slot);
void load_game(GameState *game,short slot);
bool save_load_dialog(GameState *game,short slot);
bool confirm_new_game(GameState *game);
void quit_dialog(void);
void eject_game_disks(void);
void about_dialog(void);
bool level_dialog(void);
void show_target_book(void);
void show_history(void);
void show_shortcuts(void);
void mission_time_alert(GameState *game);
bool sub_settings_dialog(void);
bool ship_settings_dialog(GameState *game);
void update_ship_settings_controls(void *dialog,short selected_ship,
                                   ShipSettings *settings);
void show_captains_log(byte *captains_log);
void draw_log_frame(void);
void show_growlers_flag(void);
void sonar_report(GameState *game);
void xo_report(GameState *game);
void read_mission_header(MissionHeader *header,short mission_number);
void write_mission(MissionHeader *header,ShipSlot *ships,
                   short mission_number);
void load_mission(MissionHeader *header,ShipSlot *ships,
                  short mission_number);
void write_mission_header(MissionHeader *header,short mission_number);
void read_ship_slot(ShipSlot *ship,short mission_number,short slot);
void write_ship_slot(ShipSlot *ship,short mission_number,short slot);
int assign_ship_name(ShipSlot *ship);
void release_names(void);
ShipClass ship_class_from_name_index(int name_index);
void start_mission(GameState *game,short mission_number);
bool extra_missions_dialog(GameState *game);
/* CODE9 mission-editor entry points; their bodies are promoted separately. */
sbyte edit_mission_dialog(GameState *game,short mission_number);
void edit_mission_ships(GameState *game,sbyte ship_count,
                        short mission_number);
void radio_for_help(GameState *game);
void mission_complete(GameState *game);
void show_sub_lost(GameState *game);
void mission_tick(GameState *game);
void radio_message_page(char *text,bool wrap,bool send_morse);
void radio_message_box(char *text,bool send_morse);
void send_radio_message_dialog(void);
bool radio_message(char *text,bool wrap,bool send_morse);
void morse_char(char character);
bool loadout_dialog(GameState *game);
void tender_resupply(GameState *game);
void set_dialog_control_value(void *dialog,short item,short value);
void draw_mines_left(Sub *sub);
void ship_init(ShipSlot *ship);
void game_tick(GameState *game);
void sub_update(GameState *game);
void launch_torpedo(Sub *sub,short tube);
void lay_mine(TubeSlot *tube,Sub *sub,int x10,int y10,int tube_number);
void torpedo_update(TubePanel *tube_panel);
void draw_torpedo_count(TubePanel *tube_panel);
void draw_tube_button(TubePanel *tube_panel,short tube);
void draw_tube_panel(TubePanel *tube_panel);
void draw_mines_left(Sub *sub);
void draw_panel_number(Rect *rect,Point *position,int value);
void draw_mine_control_panel(Sub *sub);
void draw_round_gauge(Dial *dial);
void invert_gauge_panel(void);
void draw_throttle_knob(Throttle *throttle);
void draw_control_panel(Sub *sub);
void draw_water_region(void);
void draw_view_background(GameState *game);
void remove_mine(Sub *sub,short index);
void mines_update(Sub *sub,MissionHeader *mission);
void sub_turn(Sub *sub);
void sub_depth(Sub *sub);
void sub_speed(Sub *sub);
void sub_move_position(GameState *game);
void sub_oxygen(Sub *sub);
void sub_power(Sub *sub);
void alert(char *text);
void draw_power_buttons(PowerPanel *power);
void draw_helm_buttons(Helm *helm);
void flash_button(Flash *flash);
void damage_subsystem(Sub *sub,DamageSystem system);
void draw_damage_panel(Sub *sub,DamageSystem system);
void play_sound(byte *sound_record,bool asynchronous);
void draw_dot(short h,short v);
void draw_needle(short x,short y,short length,short degrees);
void draw_string(char *text);
void draw_crosshair(void);
void clear_screen(void);
void redraw_all(GameState *game);
void redraw_port(GrafPtr port,GameState *game);
void draw_patrol_chart(void);
void draw_quadrant_chart(int quadrant);
void plot_sub_on_chart(int x,int y);
void handle_game_key(GameState *game,char key);
void handle_menu_command(int menu_hit,GameState *game);
void set_throttle_from_click(Throttle *throttle,Point *point);
void click_power_buttons(Sub *sub,Point *point);
void handle_periscope_control_click(GameState *game,Point *point);
void click_control_panel(GameState *game,Point *point);
void handle_content_click(WindowPtr window,GameState *game,EventRecord *event);
void handle_torpedo_panel_click(Sub *sub,Point *point);
void handle_mine_panel_click(Sub *sub,Point *point);
void click_rudder_planes(Sub *sub,Point *point);
void init_island_geometry(void);
void init_menu_resources(void);
void init_hit_regions(void);
void init_menus(void);
void validate_game_windows(void);
void draw_spectrum_holobyte_logo(void);
void animate_intro_wipe(void);
void draw_presents_card(void);
void scroll_gato_title(void);
void show_startup_intro(bool protection_failed);
void create_game_windows(bool protection_failed);
void radar_update(GameState *game);
void radar_draw_scope(GameState *game);
void update_ship_radar_echo(ShipSlot *ship,Sub *sub);
void update_gauges(Sub *sub);
void draw_dial_value(Dial *dial);
void draw_dial_needle(Dial *dial);
void update_level_readout(LevelGauge *gauge);
void draw_dial_digits(Dial *dial);
void draw_level_readout(LevelGauge *gauge);
void draw_oxygen_gauge(OxygenGauge *oxygen);
void draw_oxygen_bar(OxygenGauge *oxygen);
void handle_event(GameState *game);
void ship_move(ShipSlot *ship,GameState *game);
void ship_detect_sub(ShipSlot *ship,Sub *sub,GameState *game);
void resolve_ship_contacts(ShipSlot *ship,GameState *game);
void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *game,
              HitResult kind);
void draw_periscope_view(GameState *game);
void draw_periscope_direction_indicator(Periscope *periscope);
void draw_periscope_lamp(Periscope *periscope);
WindowPtr create_and_set_port(Rect *bounds,short id,short kind);

#endif
