/* Startup update-region validation recovered from Macintosh CODE3. */

#include "gato.h"

static void validate_window(WindowPtr window)
{
  BeginUpdate(window);
  EndUpdate(window);
}

void validate_game_windows(void)
{
  validate_window(panel_port);
  validate_window(view_port);
  validate_window(chart_port);
  validate_window(gauge_port);
  validate_window(periscope_port);
  validate_window(damage_port);
  validate_window(mini_chart_port);
  validate_window(gauge_text_port);
}
