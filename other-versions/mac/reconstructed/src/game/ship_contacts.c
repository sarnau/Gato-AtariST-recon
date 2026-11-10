/* Tender, collision, torpedo, and mine contacts from CODE1:4B62. */

#include "gato.h"

void resolve_ship_contacts(ShipSlot *ship,GameState *game)
{
  static bool hit_reported;
  Sub *sub;
  TubeSlot *tube;
  Point point;
  Rect mine_area;
  long distance_to_ship;
  long hit_radius;
  long index;
  short relative_course;
  int sector;

  sub = &game->sub;
  distance_to_ship = distance(sub->x10,sub->y10,ship->x10,ship->y10);
  if (sub->heading.value < ship->course)
    relative_course = (sub->heading.value - ship->course + 360) % 360;
  else
    relative_course = (ship->course + 360 - sub->heading.value) % 360;

  if (distance_to_ship < 1000 && ship->ship_class == SUB_TENDER &&
      relative_course <= 50 && sub->depth.value <= 2000 &&
      game_status.tender_visit == 0) {
    PurgeMem(0x800000L);
    CompactMem(0x800000L);
    tender_resupply(game);
    UnloadSeg(tender_resupply);
    game_status.tender_visit = true;
  }
  if (distance_to_ship >= 1000 && ship->ship_class == SUB_TENDER)
    game_status.tender_visit = false;

  if (distance_to_ship < 25) {
    if (sub->depth.value < 4600) {
      game_status.sub_afloat = SUB_LOST;
      alert("Running into ships can be hazardous to your health!");
    }
    else if (sub->depth.value < 6100) {
      /* This inner condition is unreachable in the original Macintosh code. */
      if (sub->depth.value < 4600)
        damage_subsystem(sub,SYS_RADAR);
      if (sub->periscope.up != PERISCOPE_DOWN)
        damage_subsystem(sub,SYS_PERISCOPE);
    }
  }

  hit_reported = false;
  for (index = 1; index < 11; ++index) {
    tube = &sub->tube_panel.tubes[index];
    SetPt(&point,tube->x10 / 91 - 18,tube->y10 / 91);
    if (PtInRgn(point,land_region))
      tube->active = TUBE_IDLE;
    if (tube->active != TUBE_IDLE) {
      sector = (game->sub.ships[index].course - sub->heading.value +
                (sbyte)sub->periscope.direction * -9000L + 73500L) %
               36000L / 3000L;
      switch (sector) {
      case 0:
      case 6:
        hit_radius = 50;
        break;
      case 1:
      case 5:
      case 7:
      case 11:
        hit_radius = 100;
        break;
      case 2:
      case 4:
      case 8:
      case 10:
        hit_radius = 150;
        break;
      case 3:
      case 9:
        hit_radius = 200;
        break;
      default:
        hit_radius = 50;
        break;
      }

      distance_to_ship = distance(ship->x10,ship->y10,tube->x10,tube->y10);
      if (distance_to_ship < hit_radius) {
        tube->active = TUBE_IDLE;
        if (distance_to_ship > 50)
          distance_to_ship = 50;
        ship->hit_points -=
            (9 - game_status.level) *
                (7 - ship_settings.hull_hardness[ship->ship_class]) +
            (51 - distance_to_ship);
        if (ship->hit_points < 1 && !hit_reported) {
          hit_reported = true;
          ship_hit(ship,&sub->mission,game,HIT_SUNK);
          UnloadSeg((ProcPtr)ship_hit);
        }
        if (!hit_reported) {
          ship_hit(ship,&sub->mission,game,HIT_DAMAGED);
          UnloadSeg((ProcPtr)ship_hit);
        }
      }
    }
  }

  hit_reported = false;
  for (index = 1; index <= sub_condition.mine_slots_used; ++index) {
    if (sub->laid_mines[index].timer < 1) {
      SetRect(&mine_area,sub->laid_mines[index].x10 - 91,
              sub->laid_mines[index].y10 - 91,
              sub->laid_mines[index].x10 + 91,
              sub->laid_mines[index].y10 + 91);
      SetPt(&point,ship->x10,ship->y10);
      if (PtInRect(point,&mine_area)) {
        ship->hit_points = 0;
        remove_mine(sub,index);
        if (!hit_reported) {
          hit_reported = true;
          ship_hit(ship,&sub->mission,game,HIT_SUNK);
          UnloadSeg((ProcPtr)ship_hit);
        }
      }
    }
  }
}
