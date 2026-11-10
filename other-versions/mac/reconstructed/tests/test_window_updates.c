#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short port_tokens[8];
static WindowPtr begun[8];
static WindowPtr ended[8];
static int begin_count;
static int end_count;

void BeginUpdate(WindowPtr window) { begun[begin_count++] = window; }
void EndUpdate(WindowPtr window) { ended[end_count++] = window; }

int main(void)
{
  WindowPtr expected[8];
  int index;

  panel_port = (GrafPtr)&port_tokens[0];
  view_port = (GrafPtr)&port_tokens[1];
  chart_port = (GrafPtr)&port_tokens[2];
  gauge_port = (GrafPtr)&port_tokens[3];
  periscope_port = (GrafPtr)&port_tokens[4];
  damage_port = (GrafPtr)&port_tokens[5];
  mini_chart_port = (GrafPtr)&port_tokens[6];
  gauge_text_port = (GrafPtr)&port_tokens[7];
  expected[0] = panel_port;
  expected[1] = view_port;
  expected[2] = chart_port;
  expected[3] = gauge_port;
  expected[4] = periscope_port;
  expected[5] = damage_port;
  expected[6] = mini_chart_port;
  expected[7] = gauge_text_port;

  validate_game_windows();
  assert(begin_count == 8 && end_count == 8);
  for (index = 0; index < 8; index++) {
    assert(begun[index] == expected[index]);
    assert(ended[index] == expected[index]);
  }

  puts("Mac window-update tests passed");
  return 0;
}
