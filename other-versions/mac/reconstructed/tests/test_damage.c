#include <assert.h>

#include "gato.h"

static const byte *played_sound;
static bool played_async;
static GrafPtr selected_port;
static const Rect *filled_rect;
static const unsigned char *filled_pattern;
static MenuHandle disabled_menu;
static short disabled_item;
static short power_draws;
static short panel_draws;
static DamageSystem panel_system;

void play_sound(byte *sound_record,bool asynchronous)
{
  played_sound = sound_record;
  played_async = asynchronous;
}
void SetPort(GrafPtr port) { selected_port = port; }
void FillRect(const Rect *rect,const Pattern pattern)
{
  filled_rect = rect;
  filled_pattern = pattern;
}
void DisableItem(MenuHandle menu,short item)
{
  disabled_menu = menu;
  disabled_item = item;
}
void draw_power_buttons(PowerPanel *power) { (void)power; ++power_draws; }
void draw_damage_panel(Sub *sub,DamageSystem system)
{
  (void)sub;
  ++panel_draws;
  panel_system = system;
}

int main(void)
{
  Sub sub = {0};
  char view_storage;
  char menu_storage;

  view_window = (WindowPtr)&view_storage;
  special_menu = (MenuHandle)&menu_storage;
  game_status.sub_afloat = SUB_AFLOAT;
  sub.periscope.up = PERISCOPE_UP;
  damage_subsystem(&sub,SYS_PERISCOPE);
  assert(played_sound == snd_damage && played_async == true);
  assert(game_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED);
  assert(sub_condition.hull_damage == 1);
  assert(sub.periscope.up == PERISCOPE_DOWN);
  assert(selected_port == view_window && filled_rect == &view_rect);
  assert(filled_pattern == gray_pattern);
  assert(panel_draws == 1 && panel_system == SYS_PERISCOPE);

  damage_subsystem(&sub,SYS_PERISCOPE);
  assert(sub_condition.hull_damage == 1 && panel_draws == 1);

  sub.power.mode = PROP_ELECTRIC;
  damage_subsystem(&sub,SYS_BATTERY);
  assert(sub.power.mode == PROP_OFF && power_draws == 1);
  assert(sub_condition.hull_damage == 12);

  damage_subsystem(&sub,SYS_RADIO);
  assert(disabled_menu == special_menu && disabled_item == 5);

  sub.tube_panel.bow_open = DOORS_OPEN;
  damage_subsystem(&sub,SYS_AFT_TORPEDO);
  assert(sub.tube_panel.bow_open == DOORS_CLOSED);

  sub_condition.hull_damage = 49;
  damage_subsystem(&sub,SYS_FORWARD_TORPEDO);
  assert(game_status.sub_afloat == SUB_LOST);
  return 0;
}
