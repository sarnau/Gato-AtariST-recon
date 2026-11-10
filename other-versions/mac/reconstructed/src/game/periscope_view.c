/* Complete Macintosh CODE1:51BA periscope/view renderer. */

#include "gato.h"

#define VIEW_DISTANCE 3150L
#define ISLAND_DISTANCE 3500L
#define NEAR_DISTANCE 1575L
#define VIEW_WIDTH_SCALE 544L
#define PERISCOPE_SURFACE_DEPTH 5100L


void draw_periscope_view(GameState *game)
{
  int32 distances[10];
  int32 picture_ids[10];
  int32 horizontal_positions[10];
  long visible_count;
  long index;
  long gap;
  long position;
  long bearing;
  long object_distance;
  long island_x;
  long island_y;
  long inset_x;
  long inset_y;
  long picture_id;
  ShipSlot *ship;
  GrafPtr display_port;
  BitMap saved_bits;
  PicHandle picture;
  Rect destination;
  Point sub_point;
  short horizon;

  visible_count = 0;
  if (map_mode) {
    return;
  }
  display_port = periscope_mode ? periscope_port : view_port;
  if (!((game->sub.periscope.up == PERISCOPE_UP &&
         game->sub.depth.value <= PERISCOPE_SURFACE_DEPTH &&
         game_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT) ||
        !periscope_mode)) {
    return;
  }

  for (index = 0; index <= game->sub.mission.ship_count; ++index) {
    ship = &game->sub.ships[index];
    if (ship->hit_points <= 0) {
      continue;
    }
    object_distance = distance(game->sub.x10,game->sub.y10,
                               ship->x10,ship->y10);
    if (object_distance >= VIEW_DISTANCE) {
      continue;
    }
    bearing = (course_to(game->sub.x10,game->sub.y10,
                         ship->x10,ship->y10) + 720 -
               game->sub.heading.value / 100 -
               game->sub.periscope.direction * 90) % 360;
    if (!((bearing > 270 && bearing <= 359) ||
          (bearing >= 0 && bearing < 90))) {
      continue;
    }

    distances[visible_count] = object_distance;
    picture_ids[visible_count] = ship->ship_class * 100L + 2000L +
        ((ship->course - game->sub.heading.value -
          game->sub.periscope.direction * 9000L + 73500L) % 36000L) /
        3000L;
    horizontal_positions[visible_count] =
        ((bearing + 45) % 360) * VIEW_WIDTH_SCALE / 100;
    ++visible_count;
  }

  SetPt(&sub_point,game->sub.x10 / 91 + 18,game->sub.y10 / 91);
  for (index = 0; index < 12; ++index) {
    if (!PtInRect(sub_point,&chart_proximity_rects[index])) {
      continue;
    }
    island_x = (chart_picture_rects[index].left +
                chart_picture_rects[index].right - 38) * 46L;
    island_y = (chart_picture_rects[index].top +
                chart_picture_rects[index].bottom) * 46L;
    object_distance = distance(game->sub.x10,game->sub.y10,
                               island_x,island_y);
    if (object_distance >= ISLAND_DISTANCE) {
      continue;
    }
    bearing = (course_to(game->sub.x10,game->sub.y10,
                         island_x,island_y) + 720 -
               game->sub.heading.value / 100 -
               game->sub.periscope.direction * 90) % 360;
    if (!((bearing > 270 && bearing <= 359) ||
          (bearing >= 0 && bearing < 90))) {
      continue;
    }
    distances[visible_count] = object_distance;
    picture_ids[visible_count] = chart_picture_ids[index] + 500;
    horizontal_positions[visible_count] =
        ((bearing + 45) % 360) * VIEW_WIDTH_SCALE / 100;
    ++visible_count;
  }

  horizon = (short)game_status.horizon_y;
  if (visible_count == 0) {
    if (game->sub.depth.value >= 4500 &&
        game->sub.depth.value < PERISCOPE_SURFACE_DEPTH &&
        game->sub.helm.dive_planes != PLANES_CENTRE) {
      SetPort(periscope_port);
      SetRect(&destination,0,horizon,510,69);
      FillRect(&destination,gray_pattern);
      SetRect(&destination,0,0,510,horizon);
      FillRect(&destination,game_status.daytime ? white_pattern :
                                                   black_pattern);
      draw_crosshair();
    }
    else if (periscope_view_dirty) {
      SetPort(display_port);
      periscope_view_dirty = false;
      SetRect(&destination,0,0,508,periscope_mode ? horizon : 69);
      FillRect(&destination,game_status.daytime ? white_pattern :
                                                   black_pattern);
      draw_crosshair();
    }
    return;
  }

  if (FreeMem() < 8000) {
    PurgeMem(0x800000L);
    CompactMem(0x800000L);
  }
  SetPort(display_port);
  saved_bits = display_port->port_bits;
  SetPortBits(&periscope_bitmap);
  SetRect(&destination,0,0,508,periscope_mode ? horizon : 69);
  FillRect(&destination,game_status.daytime ? white_pattern : black_pattern);

  for (gap = visible_count / 2; gap > 0; gap /= 2) {
    for (index = gap; index < visible_count; ++index) {
      position = index - gap;
      while (position >= 0 && distances[position] >
                              distances[position + gap]) {
        _SWAP(&distances[position],&distances[position + gap]);
        _SWAP(&picture_ids[position],&picture_ids[position + gap]);
        _SWAP(&horizontal_positions[position],
                         &horizontal_positions[position + gap]);
        position -= gap;
      }
    }
  }

  for (index = visible_count - 1; index >= 0; --index) {
    picture_id = picture_ids[index];
    picture = GetPicture((short)picture_id);
    copy_rect(&(*picture)->pic_frame,&destination);
    if (picture_id < 600) {
      destination.right <<= 1;
      destination.bottom <<= 1;
    }
    inset_x = (distances[index] - NEAR_DISTANCE) *
              (destination.right - destination.left) / VIEW_DISTANCE;
    inset_y = (distances[index] - NEAR_DISTANCE) *
              (destination.bottom - destination.top) / VIEW_DISTANCE;
    InsetRect(&destination,(short)inset_x,(short)inset_y);
    if (picture_id < 600) {
      OffsetRect(&destination,
          (short)(horizontal_positions[index] -
                  ((destination.left + destination.right - 30) / 2)),
          (short)(horizon - destination.bottom + 2 +
                  (VIEW_DISTANCE - distances[index]) * 15 /
                  VIEW_DISTANCE));
    }
    else {
      OffsetRect(&destination,
          (short)(horizontal_positions[index] -
                  ((destination.left + destination.right - 14) / 2)),
          (short)(horizon - destination.bottom + 2 +
                  (VIEW_DISTANCE - distances[index]) * 7 /
                  VIEW_DISTANCE));
    }
    if (RectInRgn(&destination,periscope_clip_region) &&
        destination.top < horizon) {
      DrawPicture(picture,&destination);
    }
    radar_update(game);
    SetPort(display_port);
  }

  if (periscope_mode) {
    SetRect(&destination,0,horizon,510,69);
    FillRect(&destination,gray_pattern);
    draw_crosshair();
  }
  SetPortBits(&saved_bits);
  CopyBits(&periscope_bitmap,&display_port->port_bits,
           &periscope_bitmap.bounds,&periscope_bitmap.bounds,0,0);
  periscope_view_dirty = true;
}
