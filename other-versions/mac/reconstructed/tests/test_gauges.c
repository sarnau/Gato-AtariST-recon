#include <assert.h>

#include "gato.h"

static Dial *needle_calls[3];
static Dial *value_calls[3];
static LevelGauge *level_calls[2];
static OxygenGauge *oxygen_call;
static short needle_count;
static short value_count;
static short level_count;

void draw_dial_needle(Dial *dial) { needle_calls[needle_count++] = dial; }
void draw_dial_value(Dial *dial) { value_calls[value_count++] = dial; }
void update_level_readout(LevelGauge *gauge)
{
  level_calls[level_count++] = gauge;
}
void draw_oxygen_gauge(OxygenGauge *oxygen) { oxygen_call = oxygen; }

int main(void)
{
  Sub sub = {0};

  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_SPEED_GAUGE] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_HEADING_GAUGE] = SYSTEM_INTACT;
  update_gauges(&sub);

  assert(needle_count == 2 && value_count == 2);
  assert(needle_calls[0] == &sub.depth && value_calls[0] == &sub.depth);
  assert(needle_calls[1] == &sub.heading && value_calls[1] == &sub.heading);
  assert(level_count == 2);
  assert(level_calls[0] == &sub.battery && level_calls[1] == &sub.fuel);
  assert(oxygen_call == &sub.oxygen);
  return 0;
}
