/* Ship hit/sink state and Macintosh plume rendering from CODE14:03E6. */

#include "gato.h"

static void update_explosion_display(GrafPtr display_port,GameState *game)
{
  SetPort(gauge_text_port);
  radar_update(game);
  SetPort(display_port);
}

static void draw_explosion_spray(Rect *ship_rect,long left,long height,
                                 GrafPtr display_port,GameState *game)
{
  long line;
  long width;
  long start_x;
  long end_x;
  long end_y;

  width = ship_rect->right - ship_rect->left;
  PenMode(8);
  for (line = 0; line < 70; ++line) {
    if (long_abs(Random()) > 16535)
      PenPat(black_pattern);
    else
      PenPat(white_pattern);

    start_x = left + long_abs(Random()) * width / 196608L;
    MoveTo(start_x,game_status.horizon_y);
    end_x = ship_rect->left + long_abs(Random()) * width / 32768L;
    end_y = ship_rect->top + long_abs(Random()) * height / 4 / 32768L -
            height / 4;
    LineTo(end_x,end_y);
    update_explosion_display(display_port,game);
  }
}


void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *game,
              HitResult kind)
{
  DateTimeRec date;
  MacLong seconds;
  long sunk_count;
  long index;
  long range;
  long bearing;
  long picture_id;
  long screen_x;
  long inset_x;
  long inset_y;
  long centre;
  long left;
  long right;
  long top;
  long step_rows;
  long row;
  long narrowing;
  long row_count;
  Rect plume;
  PicHandle picture;
  GrafPtr display_port;

  sunk_count = 0;
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    draw_periscope_view(game);
    ship->hit_points = 0;
    if (ship->ship_class != SUB_TENDER) {
      ReadDateTime(&seconds);
      Secs2Date(seconds,&date);
      ship_name_usage[ship->name_index] = date.month * 256 + date.day;
      for (index = 1; index <= game->sub.mission.ship_count; ++index) {
        if (game->sub.ships[index].hit_points < 1) {
          ++sunk_count;
        }
      }
      if (sunk_count >= game->sub.mission.ship_count) {
        EnableItem(special_menu,1);
        EnableItem(settings_menu,1);
        EnableItem(mission_menu,1);
        EnableItem(mission_menu,15);
      }
    }
  }

  if (!map_mode &&
      ((game->sub.periscope.up == PERISCOPE_UP &&
        game->sub.depth.value <= 5100 &&
        game_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT) ||
       !periscope_mode)) {
    range = distance(game->sub.x10,game->sub.y10,ship->x10,ship->y10);
    bearing = (course_to(game->sub.x10,game->sub.y10,
                         ship->x10,ship->y10) + 720 -
               game->sub.heading.value / 100 -
               game->sub.periscope.direction * 90) % 360;
    if (range < 3150 &&
        ((bearing > 270 && bearing <= 359) ||
         (bearing >= 0 && bearing < 90))) {
      picture_id = ship->ship_class * 100L + 2000L +
          ((ship->course - game->sub.heading.value -
            game->sub.periscope.direction * 9000L + 73500L) % 36000L) /
          3000L;
      screen_x = ((bearing + 45) % 360) * 544L / 100L;
      picture = GetPicture(picture_id);
      copy_rect(&(*picture)->pic_frame,&plume);
      inset_x = (range - 1575) * (plume.right - plume.left) / 3150;
      inset_y = (range - 1575) * (plume.bottom - plume.top) / 3150;
      InsetRect(&plume,inset_x,inset_y);
      OffsetRect(&plume,
          screen_x - ((plume.left + plume.right - 14) / 2),
          game_status.horizon_y - plume.bottom + 2 +
          (3150 - range) * 7 / 3150);
      if (kind == HIT_DAMAGED) {
        InsetRect(&plume,(plume.right - plume.left) / 4,
                         (plume.bottom - plume.top) / 4);
      }

      display_port = periscope_mode ? periscope_port : view_port;
      SetPort(display_port);
      PenMode(8);
      PenPat(gray_pattern);
      top = game_status.horizon_y -
            ((game_status.horizon_y - plume.top) * 3) / 4;
      centre = (plume.left + plume.right - 14) / 2;
      left = centre - (plume.right - plume.left) / 12;
      right = centre + (plume.right - plume.left) / 12;
      step_rows = ((game_status.horizon_y - plume.top) /
                   (right - left)) << 2;
      narrowing = 0;
      row_count = 0;
      for (row = game_status.horizon_y; row >= top; --row) {
        if (row_count == step_rows) {
          ++narrowing;
          row_count = 0;
        }
        MoveTo(left + narrowing,row);
        LineTo(right - narrowing,row);
        update_explosion_display(display_port,game);
        ++row_count;
      }

      PenPat(game_status.daytime ? white_pattern : black_pattern);
      row_count = step_rows;
      --narrowing;
      for (row = top; row < game_status.horizon_y; ++row) {
        if (row_count == step_rows) {
          --narrowing;
          row_count = 0;
        }
        MoveTo(left + narrowing,row);
        LineTo(right - narrowing,row);
        update_explosion_display(display_port,game);
        ++row_count;
      }

      if (kind == HIT_SUNK) {
        play_sound(snd_ship_explosion,true);
        draw_explosion_spray(&plume,left,
                             game_status.horizon_y - plume.top,
                             display_port,game);
        draw_explosion_spray(&plume,left,
                             game_status.horizon_y - plume.top,
                             display_port,game);
        PenPat(black_pattern);
      }
    }
  }
  else {
    play_sound(snd_ship_explosion,true);
  }

  if (ship->ship_class == SUB_TENDER && kind == HIT_SUNK) {
    alert("That was a good shot, too bad it was your subtender!");
  }
  if (ship->ship_class != SUB_TENDER && kind == HIT_SUNK &&
      mission->category == MISSION_DESTROY &&
      mission_progress.task_done == TASK_IN_PROGRESS) {
    ++mission_progress.destroy_done;
    if ((mission_progress.destroy_done == mission->required ||
         mission_progress.destroy_done >= mission->ship_count) &&
        (mission->hours < 15 ||
         mission_progress.mission_clock < mission->hours * 3600L)) {
      alert("Required number of ships have been sunk. Return to allied quadrant immediately to complete the mission");
      mission_progress.task_done = TASK_DONE;
    }
  }

  SetPort(gauge_text_port);
  PenMode(8);
  PenPat(black_pattern);
  draw_dot(ship->echo_x,ship->echo_y);
  PenMode(10);
  SetPort(periscope_port);
  PenMode(10);
  PenPat(black_pattern);
  if (kind == HIT_SUNK) {
    if (periscope_mode) {
      draw_view_background(game);
    }
    if (!periscope_mode && !map_mode) {
      SetRect(&plume,0,0,510,69);
      FillRect(&plume,white_pattern);
    }
  }
  else {
    draw_periscope_view(game);
  }
}
