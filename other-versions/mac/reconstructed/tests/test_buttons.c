#include <assert.h>

#include "gato.h"

static GrafPtr selected_port;
static const Rect *inverted_rect;
static const Rect *ovals[8];
static const unsigned char *patterns[8];
static short oval_count;
static RgnHandle regions[16];
static const unsigned char *region_patterns[16];
static short region_count;

void SetPort(GrafPtr port) { selected_port = port; }
void InvertRect(const Rect *rect) { inverted_rect = rect; }
void FillOval(const Rect *rect,const Pattern pattern)
{
  ovals[oval_count] = rect;
  patterns[oval_count] = pattern;
  ++oval_count;
}
void FillRgn(RgnHandle region,const Pattern pattern)
{
  regions[region_count] = region;
  region_patterns[region_count] = pattern;
  ++region_count;
}

int main(void)
{
  Flash flash = {0};
  PowerPanel power = {0};
  Helm helm = {0};
  char port_storage;
  char region_storage[4];

  gauge_port = (GrafPtr)&port_storage;
  assert(FLASH_ON == 0xff);
  flash.kind = FLASH_ON;
  flash_button(&flash);
  assert(selected_port == gauge_port);
  assert(inverted_rect == &flash.rect && flash.count == true);
  inverted_rect = 0;
  flash_button(&flash);
  assert(inverted_rect == 0);
  flash.kind = FLASH_OFF;
  flash_button(&flash);
  assert(inverted_rect == &flash.rect && flash.count == false);

  power.mode = PROP_DIESEL;
  draw_power_buttons(&power);
  assert(oval_count == 4);
  assert(ovals[0] == &power.buttons[0]);
  assert(ovals[1] == &power.buttons[1]);
  assert(ovals[2] == &power.buttons[2]);
  assert(ovals[3] == &power.buttons[PROP_DIESEL]);
  assert(patterns[0] == white_pattern && patterns[2] == white_pattern);
  assert(patterns[3] == black_pattern);

  rudder_left_region = (RgnHandle)&region_storage[0];
  rudder_right_region = (RgnHandle)&region_storage[1];
  dive_up_region = (RgnHandle)&region_storage[2];
  dive_down_region = (RgnHandle)&region_storage[3];
  helm.dive_planes = PLANES_UP;
  helm.rudder = RUDDER_RIGHT;
  draw_helm_buttons(&helm);
  assert(region_count == 4);
  assert(regions[0] == dive_up_region && region_patterns[0] == black_pattern);
  assert(regions[1] == dive_down_region && region_patterns[1] == white_pattern);
  assert(regions[2] == rudder_right_region && region_patterns[2] == black_pattern);
  assert(regions[3] == rudder_left_region && region_patterns[3] == white_pattern);
  assert(ovals[4] == &helm.centered_lamp && patterns[4] == white_pattern);

  region_count = 0;
  helm.dive_planes = PLANES_CENTRE;
  helm.rudder = RUDDER_CENTRE;
  draw_helm_buttons(&helm);
  assert(region_count == 8);
  assert(ovals[5] == &helm.centered_lamp && patterns[5] == black_pattern);
  return 0;
}
