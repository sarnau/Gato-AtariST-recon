/* Radar-operator and executive-officer reports recovered from Macintosh CODE8. */

#include "gato.h"

#define REPORT_LINE_LENGTH 60

static void show_report_dialog(short dialog_id,char *line1,char *line2,
                               char *line3,char *line4)
{
  DialogPtr dialog;
  short item;

  dialog = GetNewDialog(dialog_id,0,(WindowPtr)-1L);
  SetPort(dialog);
  ParamText(CtoPStr(line1),CtoPStr(line2),
            CtoPStr(line3),CtoPStr(line4));
  PtoCStr(line1);
  PtoCStr(line2);
  PtoCStr(line3);
  PtoCStr(line4);
  ModalDialog(0,&item);
  ParamText(0,0,0,0);
  DisposDialog(dialog);
}

void sonar_report(GameState *game)
{
  long nearest;
  long nearest_distance;
  long contact_count;
  long ship_index;
  long ship_distance;
  long speed;
  char number[REPORT_LINE_LENGTH];
  char count_line[REPORT_LINE_LENGTH];
  char heading_line[REPORT_LINE_LENGTH];
  char speed_line[REPORT_LINE_LENGTH];
  char range_line[REPORT_LINE_LENGTH];
  char suffix[REPORT_LINE_LENGTH];

  nearest = 0;
  contact_count = 0;
  speed = 0;
  nearest_distance = 4000;

  if (game_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT) {
    if (game->sub.depth.value < 5000) {
      for (ship_index = 0;
           ship_index <= (sbyte)game->sub.mission.ship_count;
           ship_index++) {
        ship_distance = distance(game->sub.x10,game->sub.y10,
                                 game->sub.ships[ship_index].x10,
                                 game->sub.ships[ship_index].y10);
        if (ship_distance < 3500 &&
            game->sub.ships[ship_index].hit_points > 0) {
          contact_count++;
          if (ship_distance < nearest_distance) {
            nearest_distance = ship_distance;
            nearest = ship_index;
          }
        }
      }
      if (contact_count > 0) {
        if (contact_count > 1) {
          strcpy(number," objects on the scope. Nearest object...");
        }
        else {
          strcpy(number," object on the scope. Nearest object...");
        }
        integer_to_string(contact_count,count_line);
        strcat(count_line,number);

        strcpy(heading_line,"Heading is ");
        integer_to_string(game->sub.ships[nearest].course / 100,number);
        strcpy(suffix," \241...");
        strcat(heading_line,number);
        strcat(heading_line,suffix);

        strcpy(speed_line,"Speed is ");
        if (game_status.detection <= 0) {
          speed = ship_settings.cruise_speed + game_status.level;
        }
        else if (nearest != 0) {
          speed = ship_settings.battle_speed[
                    game->sub.ships[nearest].ship_class] + game_status.level;
        }
        if (nearest == 0) {
          speed = ship_settings.cruise_speed + game_status.level;
          if (game->sub.ships[0].next_waypoint == 0) {
            speed *= 2;
          }
        }
        integer_to_string(speed,number);
        strcpy(suffix," knots...");
        strcat(speed_line,number);
        strcat(speed_line,suffix);

        strcpy(range_line,"Range ");
        integer_to_string(nearest_distance,number);
        strcat(range_line,number);
        strcpy(suffix," units.");
        strcat(range_line,suffix);
      }
      else {
        strcpy(count_line,"No objects on the scope.");
        heading_line[0] = 0;
        speed_line[0] = 0;
        range_line[0] = 0;
      }
    }
    else {
      strcpy(count_line,"Sub to deep for radar to operate.");
      heading_line[0] = 0;
      speed_line[0] = 0;
      range_line[0] = 0;
    }
  }
  else {
    strcpy(count_line,"Radar damaged.");
    heading_line[0] = 0;
    speed_line[0] = 0;
    range_line[0] = 0;
  }

  show_report_dialog(DIALOG_SONAR_REPORT,count_line,heading_line,speed_line,range_line);
}

void xo_report(GameState *game)
{
  char hull[REPORT_LINE_LENGTH];
  char condition[REPORT_LINE_LENGTH];
  char fuel[REPORT_LINE_LENGTH];
  char battery[REPORT_LINE_LENGTH];

  hull[0] = 0;
  condition[0] = 0;
  fuel[0] = 0;
  battery[0] = 0;

  if (game->sub.power_flash.count != 0) {
    strcpy(battery,"Battery charging. ");
  }
  else if (game->sub.battery.value <= 0) {
    strcpy(battery,"Battery dead. ");
  }
  else if (game->sub.battery.value <= game->sub.battery.low_level) {
    strcpy(battery,"Battery low. ");
  }
  else if (game_status.damaged_systems[SYS_BATTERY] == SYSTEM_DAMAGED) {
    strcpy(battery,"Battery damaged. ");
  }

  if (game->sub.fuel.value <= 0) {
    strcpy(fuel,"Fuel empty. ");
  }
  else if (game_status.damaged_systems[SYS_FUEL_TANK] == SYSTEM_DAMAGED) {
    strcpy(fuel,"Fuel leaking. ");
  }
  else if (game->sub.fuel.value <= game->sub.fuel.low_level) {
    strcpy(fuel,"Fuel low. ");
  }

  if (game->sub.oxygen.value <= 10000) {
    strcpy(condition,"O2 low.");
  }
  strcat(battery,fuel);
  strcat(battery,condition);

  condition[0] = 0;
  fuel[0] = 0;
  if (game_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_DAMAGED) {
    strcpy(fuel,"Dive planes damaged. ");
  }
  if (game_status.damaged_systems[SYS_RUDDER] == SYSTEM_DAMAGED) {
    strcpy(condition,"Rudder damaged.");
  }
  strcat(fuel,condition);

  condition[0] = 0;
  if (game_status.detection > 9000 && game->sub.depth.value < 30000 &&
      mission_progress.tender_alert == 0) {
    strcpy(condition,"We've been detected. ");
  }
  else if (game_status.detection > 0 && game->sub.depth.value < 30000 &&
           mission_progress.tender_alert == 0) {
    strcpy(condition,"We might have lost them. ");
  }
  else if (game->sub.depth.value >= 30000) {
    strcpy(condition,"Extreme Pressure on outer hull.");
  }

  if (sub_condition.hull_damage > 0 && sub_condition.hull_damage < 20) {
    strcpy(hull,"Sub lightly damaged.");
  }
  else if (sub_condition.hull_damage >= 20 &&
           sub_condition.hull_damage < 30) {
    strcpy(hull,"Sub moderately damaged.");
  }
  else if (sub_condition.hull_damage >= 30 &&
           sub_condition.hull_damage < 40) {
    strcpy(hull,"Sub heavily damaged.");
  }
  else if (sub_condition.hull_damage >= 40) {
    strcpy(hull,"Extreme damage to sub.");
  }

  if (battery[0] == 0 && fuel[0] == 0 &&
      condition[0] == 0 && hull[0] == 0) {
    strcpy(battery,"All secure Captain.");
  }

  while (battery[0] == 0) {
    strcpy(battery,fuel);
    strcpy(fuel,condition);
    strcpy(condition,hull);
    hull[0] = 0;
  }

  if (fuel[0] != 0 || condition[0] != 0 || hull[0] != 0) {
    while (fuel[0] == 0) {
      strcpy(fuel,condition);
      strcpy(condition,hull);
      hull[0] = 0;
    }
  }

  if (condition[0] != 0 || hull[0] != 0) {
    while (condition[0] == 0) {
      strcpy(condition,hull);
      hull[0] = 0;
    }
  }

  show_report_dialog(DIALOG_XO_REPORT,battery,fuel,condition,hull);
}
