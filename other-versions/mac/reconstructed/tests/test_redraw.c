#include <assert.h>
#include <stdio.h>

#include "gato.h"

static GrafPtr calls[16];
static int call_count;
static GameState *expected_game;
static short ports[10];
static GrafPtr original_port = (GrafPtr)&ports[9];
static int set_port_count;

void GetPort(GrafPtr *port)
{
  *port = original_port;
}

void SetPort(GrafPtr port)
{
  assert(port == original_port);
  set_port_count++;
}

void redraw_port(GrafPtr port,GameState *game)
{
  assert(game == expected_game);
  calls[call_count++] = port;
}

static void reset_calls(void)
{
  call_count = 0;
  set_port_count = 0;
}

static void check_call(int index,GrafPtr port)
{
  assert(calls[index] == port);
}

int main(void)
{
  GameState game;

  expected_game = &game;
  gauge_text_port = (GrafPtr)&ports[0];
  mini_chart_port = (GrafPtr)&ports[1];
  damage_port = (GrafPtr)&ports[2];
  periscope_port = (GrafPtr)&ports[3];
  panel_port = (GrafPtr)&ports[4];
  chart_port = (GrafPtr)&ports[5];
  view_port = (GrafPtr)&ports[6];
  gauge_port = (GrafPtr)&ports[7];

  map_mode = false;
  periscope_mode = false;
  redraw_all(&game);
  assert(call_count == 5);
  check_call(0,gauge_text_port);
  check_call(1,mini_chart_port);
  check_call(2,damage_port);
  check_call(3,view_port);
  check_call(4,gauge_port);
  assert(set_port_count == 1);

  reset_calls();
  periscope_mode = true;
  redraw_all(&game);
  assert(call_count == 5);
  check_call(0,gauge_text_port);
  check_call(1,mini_chart_port);
  check_call(2,damage_port);
  check_call(3,periscope_port);
  check_call(4,gauge_port);

  reset_calls();
  periscope_mode = false;
  map_mode = true;
  redraw_all(&game);
  assert(call_count == 4);
  check_call(0,gauge_text_port);
  check_call(1,panel_port);
  check_call(2,chart_port);
  check_call(3,gauge_port);

  reset_calls();
  periscope_mode = true;
  redraw_all(&game);
  assert(call_count == 7);
  check_call(0,gauge_text_port);
  check_call(1,mini_chart_port);
  check_call(2,damage_port);
  check_call(3,periscope_port);
  check_call(4,panel_port);
  check_call(5,chart_port);
  check_call(6,gauge_port);

  puts("Mac redraw-dispatch tests passed");
  return 0;
}
