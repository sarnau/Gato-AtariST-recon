/*
 * ships.c - Enemy ships and the tender: movement, detection, attacks, hits and resupply
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001548a: ship_detect_sub */
/* Can this ship see the sub? Sets detection 18000 and the last known position/depth; also ships
   attacking the tender (slot 0) */

void ship_detect_sub(ShipSlot *ship,Sub *sub,GameState *gs)

{
  static byte snd_alarm[14] = {44,0,0,0,0,0,0,56,16,0,0,0,21,3}; /* 0002a00a; YM2149 register image for play_sound(). */
  Propulsion PVar1;
  int horiz_dist;
  int tmp;
  int rnd;
  int score;
  int visibility;
  int engine_factor;
  
  if (ship->ship_class != SUB_TENDER) {
    horiz_dist = distance((gs->sub).ships[0].x10,(gs->sub).ships[0].y10,ship->x10,
                          ship->y10);
    if ((horiz_dist < 2000) && (0 < (gs->sub).ships[0].hit_points)) {
      g_status.last_known_x = (gs->sub).ships[0].x10;
      g_status.last_known_y = (gs->sub).ships[0].y10;
      g_status.detection = 18000;
      g_progress.tender_alert = 1;
      g_status.last_known_depth = 0;
      if (horiz_dist < 200) {
        (gs->sub).ships[0].hit_points = 0;
        DisableItem(menu_special,3);
        g_progress.tender_alert = 0;
        g_status.detection = 0;
        menu_hit_menu = MENU_NONE;
        radio_message_box("MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK",true);
      }
    }
    else {
      score = distance(sub->x10,sub->y10,ship->x10,ship->y10);
      horiz_dist = distance(0,0,score,(sub->depth).value / 10);
      if (horiz_dist < 4501) {
        PVar1 = (sub->power).mode;
        if (PVar1 == PROP_OFF) {
          engine_factor = 0;
        }
        else if (PVar1 == PROP_ELECTRIC) {
          engine_factor = 1;
        }
        else if (PVar1 == PROP_DIESEL) {
          engine_factor = 2;
        }
        tmp = (sub->throttle).setting;
        if (tmp < 0) {
          tmp = -tmp;
        }
        else {
          tmp = (sub->throttle).setting;
        }
        rnd = xbios(Random);
        if ((((rnd + 0x8000) % 101 + tmp * engine_factor * 62 + (char)g_status.level * 20) *
            4500) / horiz_dist < 780) {
          if ((score < 2501) && ((sub->depth).value < 4500)) {
            visibility = 0;
            horiz_dist = (sub->depth).value;
            if ((2000 < horiz_dist) &&
               ((horiz_dist < 5001 && ((sub->periscope).up != PERISCOPE_DOWN)))) {
              visibility = 200;
            }
            horiz_dist = (sub->depth).value;
            if (horiz_dist < 2001) {
              visibility = (2000 - horiz_dist) / 7 + 200;
            }
            horiz_dist = (sub->speed).value;
            tmp = xbios(Random);
            score = (((tmp + 0x8000) % 151 +
                     horiz_dist / 28 + visibility + (char)g_status.level * 20) * 2500) /
                    score;
            if (g_status.daytime == NIGHT_TIME) {
              score = score / 2;
            }
            if (899 < score) {
              g_status.detection = 18000;
              g_status.last_known_x = sub->x10;
              g_status.last_known_y = sub->y10;
              g_progress.tender_alert = 0;
              g_status.last_known_depth = (sub->depth).value;
              DisableItem(menu_settings,1);
              g_status.time_scale = 1;
              g_status.rapid_sub = RAPID_SUB_OFF;
              CheckItem(menu_special,1,0);
              DisableItem(menu_special,1);
              DisableItem(menu_mission,1);
              DisableItem(menu_mission,15);
              g_status.menus_enabled = MENUS_DISABLED;
            }
          }
        }
        else {
          if (g_status.menus_enabled != MENUS_DISABLED) {
            DisableItem(menu_settings,1);
            g_status.time_scale = 1;
            g_status.rapid_sub = RAPID_SUB_OFF;
            CheckItem(menu_special,1,0);
            DisableItem(menu_special,1);
            DisableItem(menu_mission,1);
            DisableItem(menu_mission,15);
            g_status.menus_enabled = MENUS_DISABLED;
          }
          g_status.detection = 18000;
          g_status.last_known_x = sub->x10;
          g_status.last_known_y = sub->y10;
          g_progress.tender_alert = 0;
          g_status.last_known_depth = (sub->depth).value;
          if (g_status.alarm_cooldown < 1) {
            play_sound((char *)snd_alarm);
            g_status.alarm_cooldown = 240;
          }
        }
      }
    }
  }
}

/* Ghidra address 0x00015f10: ship_init */
/* Set up a mission ship: start position, hit points, speed, armed flag */

void ship_init(ShipSlot *ship)

{
  short course;
  
  SetPort(port_map);
  ship->x = ship->waypoint_x[1];
  ship->y = ship->waypoint_y[1];
  ship->next_waypoint = 2;
  ship->armed = SHIP_ARMED;
  ship->echo_timer = 0;
  ship->hit_points = 45;
  course = course_to(ship->waypoint_x[1] / 10,ship->waypoint_y[1] / 10,ship->waypoint_x[2] / 10,
                     ship->waypoint_y[2] / 10);
  ship->course = course * 100;
  switch(ship->ship_class) {
  case PT_BOAT:
    ship->speed = 30;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 37;
    break;
  case DESTROYER:
    ship->speed = 35;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 45;
    break;
  case FREIGHTER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 43;
    break;
  case TROOP_CARRIER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 41;
    break;
  case TANKER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 39;
  }
}

/* Ghidra address 0x0001603e: ship_move */
/* One ship's move: waypoints, steering off shoals (away from island_chart_rects' centre, which can
   point at the island), fleeing or hunting the last known position, gunfire, depth charges */

void ship_move(ShipSlot *ship,GameState *gs)

{
  static byte snd_gunfire[14] = {0,0,0,0,0,0,11,7,16,16,16,0,24,0}; /* 00029fd2; YM2149 register image for play_sound(). */
  static byte snd_depth_charge[14] = {0,0,0,0,0,0,31,7,16,16,16,0,112,0}; /* 00029fee; YM2149 register image for play_sound(). */
  int i2;
  bool at_waypoint;
  short course2;
  int rnd;
  int i;
  short saved_colors [16];
  Terrain terrain;
  int dy;
  int dx;
  Sub *sub;
  Rect r;
  Point pt;
  short island_y;
  short island_x;
  short step;
  short target_y;
  short target_x;
  int charge_miss;
  int dist_to_sub;
  int dist_to_last_known;
  int ship_quadrant;
  int turn_delta;
  int sub_qy;
  int sub_qx;
  int course;
  byte next_wp;
  
  vswr_mode(vdi_handle,MD_REPLACE);
  set_line_color(COLOR_WHITE);
  g_ship_settings.cruise_speed = g_ship_settings.cruise_speed + 3;
  ship->speed = ship->speed + 8;
  sub = &gs->sub;
  i2 = (char)ship->next_waypoint;
  target_x = (ship->waypoint_x[i2] / 10);
  target_y = (ship->waypoint_y[i2] / 10);
  step = (((((char)g_status.level + g_ship_settings.cruise_speed) *
                   3500 + 5000) * g_ship_dt) / 10000);
  if ((ship->ship_class == SUB_TENDER) && (i2 == 0)) {
    step = step << 1;
  }
  terrain = island_at(ship->x / 727 + 22,ship->y / 1590);
  if (terrain == TERRAIN_SHOAL) {
    ship_quadrant = ship->x10 / 5000 + 1 + (3 - ship->y10 / 5000) * 5;
    for (i2 = 0; i2 < 12; i2 = i2 + 1) {
      if (island_quadrants[i2] == ship_quadrant) {
        island_x = (island_chart_rects[i2].left + island_chart_rects[i2].right + -38) * 46;
        island_y = (island_chart_rects[i2].top + island_chart_rects[i2].bottom) * 46;
        course2 = course_to(ship->x10,ship->y10,island_x,island_y);
        course = (course2 + 180) % 360;
      }
    }
  }
  else if ((g_status.detection < 1) || (ship->ship_class == SUB_TENDER)) {
    course2 = course_to(ship->x10,ship->y10,target_x,target_y);
    course = course2;
  }
  else if (g_ship_settings.aggressive[(char)ship->ship_class] == 0) {
    i2 = distance(ship->x10,ship->y10,sub->x10,sub->y10);
    if (i2 < 5000) {
      course2 = course_to(ship->x10,ship->y10,sub->x10,sub->y10);
      course = (course2 + 180) % 360;
      step = (((((char)g_status.level + ship->speed) * 3500 + 5000) * g_ship_dt)
                    / 10000);
    }
    else {
      course2 = course_to(ship->x10,ship->y10,target_x,target_y);
      course = course2;
    }
  }
  else {
    course2 = course_to(ship->x10,ship->y10,g_status.last_known_x,g_status.last_known_y);
    course = course2;
    step = (((((char)g_status.level + ship->speed) * 3500 + 5000) * g_ship_dt) /
                  10000);
    dist_to_last_known =
         distance(ship->x10,ship->y10,g_status.last_known_x,g_status.last_known_y);
    if ((dist_to_last_known < (char)g_status.level * 250 + 500) &&
       (g_status.attack_cooldown < 1)) {
      g_status.attack_cooldown = 60;
      dist_to_sub = distance(sub->x10,sub->y10,ship->x10,ship->y10);
      if ((100 < dist_to_last_known) && ((sub->depth).value < 3000)) {
        i2 = TickCount();
        if (((i2 % 3 == 0) && (dist_to_sub < (char)g_status.level * 250 + 500)) &&
           (0 < (char)g_status.level)) {
          play_sound((char *)snd_gunfire);
          i2 = TickCount();
          damage_subsystem(sub,i2 % 12);
        }
      }
      if ((dist_to_last_known < 100) && (2500 < (sub->depth).value)) {
        i2 = (g_status.last_known_depth - (sub->depth).value) / 10;
        if (i2 < 0) {
          i2 = -i2;
        }
        else {
          i2 = (g_status.last_known_depth - (sub->depth).value) / 10;
        }
        charge_miss = distance(0,0,dist_to_sub,i2);
        charge_miss = charge_miss / 10;
        if (charge_miss < 300) {
          if (charge_miss < 14) {
            play_sound((char *)snd_depth_charge);
            for (i = 0; i < 4; i = i + 1) {
              i2 = xbios(Setcolor,i,-1);
              saved_colors[i] = i2;
            }
            for (i = 0; i < 4; i = i + 1) {
              xbios(Setcolor,i,1);
            }
            i2 = 14 - charge_miss;
            rnd = xbios(Random);
            if (rnd * i2 < 0) {
              i2 = 14 - charge_miss;
              rnd = xbios(Random);
              rnd = -(rnd * i2);
            }
            else {
              i2 = 14 - charge_miss;
              rnd = xbios(Random);
              rnd = rnd * i2;
            }
            for (i = 0; i < 6000; i = i + 1) {
            }
            for (i = 0; i < 4; i = i + 1) {
              xbios(Setcolor,i,saved_colors[i]);
            }
            damage_subsystem(sub,rnd / 0x8001);
          }
          else {
            play_sound((char *)snd_depth_charge);
          }
        }
      }
    }
  }
  turn_delta = ((course * 100 - ship->course) + 36000) % 36000;
  if (turn_delta != 0) {
    if (turn_delta < 18000) {
      ship->course = g_ship_dt * 2 * g_ship_settings.cruise_speed + ship->course;
    }
    else {
      ship->course = ship->course - g_ship_dt * 2 * g_ship_settings.cruise_speed;
    }
  }
  i2 = (ship->course + 36000) % 36000;
  ship->course = i2;
  course2 = isin(i2 / 100);
  dx = (course2 * step) / 10000;
  course2 = isin(ship->course / 100 + 90);
  dy = -(course2 * step) / 10000;
  ship->x = ship->x + dx;
  ship->y = ship->y + dy;
  ship->x10 = (ship->x / 10);
  ship->y10 = (ship->y / 10);
  if (g_map_mode == MAIN_SCREEN) {
    if (((char)g_status.level < 6) || (ship->ship_class == SUB_TENDER)) {
      SetPort(port_minichart);
      sub_qx = sub->x / 50000;
      sub_qy = sub->y / 50000;
      draw_dot((ship->x + sub_qx * -50000) / 368,(ship->y + sub_qy * -50000) / 794);
    }
  }
  else if (((char)g_status.level < 3) || (ship->ship_class == SUB_TENDER)) {
    SetPort(port_map);
    i2 = ship->x / 727 + 22;
    if (i2 < 370) {
      draw_dot(i2,ship->y / 1590);
    }
  }
  SetRect(&r,target_x + -200,target_y + -200,target_x + 200,target_y + 200);
  SetPt(&pt,ship->x10,ship->y10);
  at_waypoint = PtInRect(&pt,&r);
  if (at_waypoint) {
    next_wp = ship->next_waypoint + 1;
    ship->next_waypoint = next_wp;
    if ((char)ship->waypoint_count < (char)next_wp) {
      ship->next_waypoint = ship->loop_waypoint;
    }
  }
  resolve_ship_contacts(ship,gs);
  g_ship_settings.cruise_speed = g_ship_settings.cruise_speed + -3;
  ship->speed = ship->speed + -8;
}

/* Ghidra address 0x00016cf0: resolve_ship_contacts */
/* Torpedo hits, collisions and the tender resupply check for one ship */

void resolve_ship_contacts(ShipSlot *ship,GameState *gs)

{
  static byte mine_hit_reported; /* 0002ccce */
  sbyte hp_left;
  bool in_mine_area;
  int i;
  Point pt;
  Rect mine_area;
  Sub *sub;
  short rel_course;
  int hit_radius;
  int dist;
  
  sub = &gs->sub;
  dist = distance((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10);
  i = (sub->heading).value;
  if (i < ship->course) {
    rel_course = (((i - ship->course) + 360) % 360);
  }
  else {
    rel_course = (((ship->course + 360) - (sub->heading).value) % 360);
  }
  if ((((dist < 1000) && (ship->ship_class == SUB_TENDER)) && (rel_course < 51)) &&
     (((sub->depth).value < 2001 && (g_status.tender_visit == TENDER_AWAY)))) {
    tender_resupply(gs);
    g_status.tender_visit = TENDER_RESUPPLIED;
  }
  if ((999 < dist) && (ship->ship_class == SUB_TENDER)) {
    g_status.tender_visit = TENDER_AWAY;
  }
  if (dist < 100) {
    if ((sub->depth).value < 2500) {
      g_status.sub_afloat = SUB_LOST;
      alert("You collided with a ship!");
    }
    else if (((sub->depth).value < 4000) &&
            (damage_subsystem(sub,2), (sub->periscope).up != PERISCOPE_DOWN)) {
      damage_subsystem(sub,0);
    }
  }
  mine_hit_reported = 0;
  i = 1;
  do {
    if (10 < i) {
      mine_hit_reported = 0;
      for (i = 1; i <= g_condition.mine_slots_used; i = i + 1) {
        if ((gs->sub).laid_mines[i].timer < 1) {
          SetRect(&mine_area,(gs->sub).laid_mines[i].x10 + -91,(gs->sub).laid_mines[i].y10 + -91,
                  (gs->sub).laid_mines[i].x10 + 91,(gs->sub).laid_mines[i].y10 + 91);
          SetPt(&pt,ship->x10,ship->y10);
          in_mine_area = PtInRect(&pt,&mine_area);
          if (in_mine_area) {
            ship->hit_points = 0;
            remove_mine(&gs->sub,i);
            if (mine_hit_reported == 0) {
              mine_hit_reported = 1;
              ship_hit(ship,&(gs->sub).mission,gs,HIT_SUNK);
            }
          }
        }
      }
      return;
    }
    SetPt(&pt,(sub->tube_panel).tubes[i].x10 / 91 + -18,
          (sub->tube_panel).tubes[i].y10 / 91);
    if ((sub->tube_panel).tubes[i].active == TUBE_IDLE) goto next_tube;
    switch(((((gs->sub).ships[i].course - (gs->sub).heading.value) +
                    (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) / 3000) {
    case 0:
      goto radius_50;
    case 1:
      break;
    case 2:
      goto radius_150;
    case 3:
      goto radius_200;
    case 4:
      goto radius_150;
    case 5:
      break;
    case 6:
radius_50:
      hit_radius = 50;
      goto check_hit;
    case 7:
      break;
    case 8:
      goto radius_150;
    case 9:
radius_200:
      hit_radius = 200;
      goto check_hit;
    case 10:
radius_150:
      hit_radius = 150;
      goto check_hit;
    case 11:
      break;
    default:
      hit_radius = 50;
      goto check_hit;
    }
    hit_radius = 100;
check_hit:
    dist = distance(ship->x10,ship->y10,(sub->tube_panel).tubes[i].x10,
                    (sub->tube_panel).tubes[i].y10);
    if (dist < hit_radius) {
      (sub->tube_panel).tubes[i].active = TUBE_IDLE;
      if (50 < dist) {
        dist = 50;
      }
      hp_left = ship->hit_points -
                ((9 - g_status.level) *
                 (7 - g_ship_settings.hull_hardness[(char)ship->ship_class]) +
                (51 - (char)dist));
      ship->hit_points = hp_left;
      if ((hp_left < 1) && (mine_hit_reported == 0)) {
        mine_hit_reported = 1;
        ship_hit(ship,&(gs->sub).mission,gs,HIT_SUNK);
      }
      if (mine_hit_reported == 0) {
        ship_hit(ship,&(gs->sub).mission,gs,HIT_DAMAGED);
      }
    }
next_tube:
    i = i + 1;
  } while( true );
}

/* Ghidra address 0x0001a5b8: island_at */
/* Terrain at a point on the map, from the colour of the map picture P.1 there: colour 3
   TERRAIN_SHOAL (the shallows round an island: the sub runs aground, ships steer away, rescues
   happen here), 0 TERRAIN_LAND (the sub is lost), 1/2 TERRAIN_WATER */

Terrain island_at(int x,int y)

{
  Terrain terrain;
  short index;
  short pel;
  
  xbios(Setscreen,pic_map_screen.fd_addr,-1,-1);
  v_get_pixel(vdi_handle,x + 248,y + 70,&pel,&index);
  xbios(Setscreen,phys_screen,-1,-1);
  if (index == 3) {
    terrain = TERRAIN_SHOAL;
  }
  if (index == 2) {
    terrain = TERRAIN_WATER;
  }
  if (index == 1) {
    terrain = TERRAIN_WATER;
  }
  if (index == 0) {
    terrain = TERRAIN_LAND;
  }
  return terrain;
}

/* Ghidra address 0x0001c468: ship_hit */
/* A torpedo or mine hit on a ship: water-plume animation on the periscope view (bigger for HIT_SUNK
   than HIT_DAMAGED), the sinking date into the name table, the subtender message, the
   Destroy-mission check */

void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *gs,HitResult kind)

{
  static byte snd_explosion_1[14] = {0,0,0,0,0,0,28,7,16,16,16,0,27,0}; /* 0002a034; YM2149 register image for play_sound(). */
  static byte snd_explosion_2[14] = {0,0,0,0,0,0,31,7,16,16,16,0,122,3}; /* 0002a042; YM2149 register image for play_sound(). */
  short course;
  int j;
  int k;
  int i;
  int delay;
  int dist;
  int width;
  int count;
  int inset;
  int bearing;
  Rect plume;
  int plume_left;
  int rows_per_step;
  int line_y;
  int top_y;
  
  k = 0;
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
    ship->hit_points = 0;
    if (ship->ship_class != SUB_TENDER) {
      g_name_used[ship->name_index] = g_date;
      for (i = 1; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
        if ((gs->sub).ships[i].hit_points < 1) {
          k = k + 1;
        }
      }
      if ((char)(gs->sub).mission.ship_count <= k) {
        EnableItem(menu_special,1);
        EnableItem(menu_settings,1);
        EnableItem(menu_mission,1);
        EnableItem(menu_mission,15);
      }
    }
  }
  if (g_map_mode == MAIN_SCREEN) {
    if ((((((gs->sub).periscope.up != PERISCOPE_DOWN) && ((gs->sub).depth.value < 5101)) &&
         (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)) &&
       (dist = distance((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10),
       dist < 3150)) {
      course = course_to((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10);
      bearing = ((course -
                 ((char)(gs->sub).periscope.direction * 90 + (gs->sub).heading.value / 100))
                + 360) % 360;
      if (((270 < bearing) && (bearing < 360)) || ((-46 < bearing && (bearing < 46)))) {
        if (180 < bearing) {
          bearing = bearing + -360;
        }
        copy_rect(&plume,&view_pictures
                          [(((ship->course - (gs->sub).heading.value) +
                             (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) /
                           3000 + (char)ship->ship_class * 12].frame);
        k = plume.right;
        i = plume.bottom;
        if (1600 < dist) {
          k = (k * 1600) / dist;
          i = (i * 1600) / dist;
        }
        width = (k * 1600) / dist;
        dist = (i * 1600) / dist;
        plume.left = ((short)((bearing * 319) / 45) + 319) - (short)((width / 4) / 2);
        plume.bottom = (dist / 4);
        plume.top = ((short)g_status.horizon_y + -1) - plume.bottom;
        plume.right = width / 4 + plume.left;
        plume.bottom = plume.bottom + plume.top;
        if (kind == HIT_DAMAGED) {
          InsetRect(&plume,(plume.right - plume.left) / 4,
                    (plume.bottom - plume.top) / 4);
        }
        i = g_status.horizon_y - ((g_status.horizon_y - plume.top) * 3) / 4;
        j = (plume.left + plume.right + -14) / 2;
        k = (plume.right - plume.left) / 12;
        plume_left = j - k;
        k = k + j;
        rows_per_step = (g_status.horizon_y - plume.top) / (k - plume_left) << 2;
        inset = 0;
        count = 0;
        for (j = g_status.horizon_y; i <= j; j = j + -1) {
          if (count == rows_per_step) {
            inset = inset + 1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_BLUE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,j);
          LineTo(k - inset,j);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             (((inset + plume_left < 94 || (k - inset < 94)) ||
              ((545 < inset + plume_left || (545 < k - inset)))))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        inset = inset + -1;
        count = rows_per_step;
        for (; i < g_status.horizon_y; i = i + 1) {
          if (count == rows_per_step) {
            inset = inset + -1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_WHITE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,i);
          LineTo(k - inset,i);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             ((((inset + plume_left < 94 || (k - inset < 94)) || (545 < inset + plume_left)) ||
              (545 < k - inset)))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
            xbios(Setscreen,phys_screen,-1,-1);
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        if (kind == HIT_SUNK) {
          play_sound((char *)snd_explosion_1);
          for (delay = 0; delay < 16000; delay = delay + 1) {
          }
          play_sound((char *)snd_explosion_2);
          set_line_color(COLOR_RED);
          vswr_mode(vdi_handle,MD_REPLACE);
          for (k = 0; k < 30; k = k + 1) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            line_y = g_status.horizon_y;
            i = plume.left + (plume.right - plume.left) / 2;
            j = xbios(Random);
            if (j < 0) {
              j = xbios(Random);
              j = -j;
            }
            else {
              j = xbios(Random);
            }
            j = plume.left + j % (plume.right - plume.left);
            top_y = plume.top;
            MoveTo(i,line_y);
            LineTo(j,top_y);
            if ((g_periscope_mode != VIEW_BRIDGE) &&
               (((i < 94 || (j < 94)) || ((545 < i || (545 < j)))))) {
              xbios(Setscreen,back_screen.fd_addr,-1,-1);
              draw_periscope_mask_upper_left();
              draw_periscope_mask_lower_left();
              draw_periscope_mask_upper_right();
              draw_periscope_mask_lower_right();
            }
            xbios(Setscreen,phys_screen,-1,-1);
            copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
            SetPort(port_instruments);
            radar_update(gs);
            SetPort(port_view);
          }
        }
      }
    }
  }
  else {
    play_sound((char *)snd_explosion_1);
    for (delay = 0; delay < 16000; delay = delay + 1) {
    }
    play_sound((char *)snd_explosion_2);
  }
  if ((ship->ship_class == SUB_TENDER) && (kind == HIT_SUNK)) {
    alert("That was a good shot");
    alert("Too bad it was your subtender!");
  }
  if (((((ship->ship_class != SUB_TENDER) && (kind == HIT_SUNK)) &&
       (mission->category == MISSION_DESTROY)) &&
      ((g_progress.task_done == TASK_IN_PROGRESS &&
       ((g_progress.mission_count = g_progress.mission_count + 1,
        (char)mission->required == g_progress.mission_count ||
        ((char)mission->ship_count <= g_progress.mission_count)))))) &&
     (((char)mission->hours < 15 ||
      (g_progress.mission_clock < (char)mission->hours * 3600)))) {
    alert("Required number of ships have been sunk.");
    alert("Return to allied area.");
    g_progress.task_done = TASK_DONE;
  }
  SetPort(port_instruments);
  if ((0 < ship->echo_timer) && ((gs->sub).depth.value < 4600)) {
    draw_dot(ship->echo_x,ship->echo_y);
  }
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    if (g_map_mode == MAIN_SCREEN) {
      draw_view_background(gs);
    }
  }
  else {
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
  }
}

/* Ghidra address 0x0001d004: init_ship_avoidance_island_rects */
/* island_chart_rects: square-pixel island rects (920 map units a pixel) in island_quadrants order,
   used only by ship_move to steer ships off shoals; no ST chart uses this scale (probably the Mac
   version's map) */

void init_ship_avoidance_island_rects(void)

{
  SetRect(island_chart_rects,98,181,114,202);
  SetRect(island_chart_rects + 1,201,179,218,199);
  SetRect(island_chart_rects + 2,255,193,278,210);
  SetRect(island_chart_rects + 3,47,137,63,155);
  SetRect(island_chart_rects + 4,189,125,206,143);
  SetRect(island_chart_rects + 5,251,130,269,151);
  SetRect(island_chart_rects + 6,32,81,51,100);
  SetRect(island_chart_rects + 7,155,81,172,100);
  SetRect(island_chart_rects + 8,204,73,220,92);
  SetRect(island_chart_rects + 9,42,11,62,31);
  SetRect(island_chart_rects + 10,147,26,166,45);
  SetRect(island_chart_rects + 11,191,12,205,35);
  island_quadrants[0] = 2;
  island_quadrants[1] = 4;
  island_quadrants[2] = 5;
  island_quadrants[3] = 6;
  island_quadrants[4] = 9;
  island_quadrants[5] = 10;
  island_quadrants[6] = 11;
  island_quadrants[7] = 13;
  island_quadrants[8] = 14;
  island_quadrants[9] = 16;
  island_quadrants[10] = 18;
  island_quadrants[0xb] = 19;
}

/* Ghidra address 0x0001db98: init_tender */
/* Ship slot 0: the subtender's route */

void init_tender(GameState *gs)

{
  (gs->sub).ships[0].next_waypoint = 2;
  (gs->sub).ships[0].waypoint_count = 7;
  (gs->sub).ships[0].loop_waypoint = 1;
  (gs->sub).ships[0].ship_class = SUB_TENDER;
  (gs->sub).ships[0].echo_timer = 0;
  (gs->sub).ships[0].hit_points = 45;
  (gs->sub).ships[0].course = 9000;
  (gs->sub).ships[0].waypoint_x[1] = 4362;
  (gs->sub).ships[0].waypoint_y[1] = 147870;
  (gs->sub).ships[0].waypoint_x[2] = 63976;
  (gs->sub).ships[0].waypoint_y[2] = 198750;
  (gs->sub).ships[0].waypoint_x[3] = 90875;
  (gs->sub).ships[0].waypoint_y[3] = 201930;
  (gs->sub).ships[0].waypoint_x[4] = 95237;
  (gs->sub).ships[0].waypoint_y[4] = 152640;
  (gs->sub).ships[0].waypoint_x[5] = 23264;
  (gs->sub).ships[0].waypoint_y[5] = 103350;
  (gs->sub).ships[0].waypoint_x[6] = 1454;
  (gs->sub).ships[0].waypoint_y[6] = 104940;
  (gs->sub).ships[0].waypoint_x[7] = 1454;
  (gs->sub).ships[0].waypoint_y[7] = 138330;
  (gs->sub).ships[0].x = 15994;
  (gs->sub).ships[0].y = 147870;
}

/* Ghidra address 0x0001ef6c: resupply_step_hook_stub */
/* Empty (rts only); called from tender_resupply */

void resupply_step_hook_stub(int param_1)

{
}

/* Ghidra address 0x000213ea: tender_resupply */
/* Refuel, recharge, repair all systems, choose loadout again and reload torpedoes; puts the tender
   back on its route (waypoint 1) after Radio for help */

void tender_resupply(GameState *gs)

{
  static byte snd_pump[14] = {255,0,0,0,0,0,0,56,16,0,0,0,3,4}; /* 0002a026; YM2149 register image for play_sound(). */
  DamageSystem sys;
  int delay;
  LevelGauge *gauge;
  int new_torpedoes;
  int old_torpedoes;
  int *torpedoes_p;
  
  SetPort(port_panel);
  while ((gs->sub).fuel.value < 390000) {
    gauge = &(gs->sub).fuel;
    gauge->value = gauge->value + 10000;
    play_sound((char *)snd_pump);
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
    update_level_readout(&(gs->sub).fuel);
    resupply_step_hook_stub(500);
  }
  (gs->sub).fuel.value = 400000;
  update_level_readout(&(gs->sub).fuel);
  while ((gs->sub).battery.value < 990000) {
    gauge = &(gs->sub).battery;
    gauge->value = gauge->value + 10000;
    play_sound((char *)snd_pump);
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
    update_level_readout(&(gs->sub).battery);
    resupply_step_hook_stub(250);
  }
  (gs->sub).battery.value = 1000000;
  update_level_readout(&(gs->sub).battery);
  (gs->sub).power_flash.kind = FLASH_OFF;
  flash_button(&(gs->sub).power_flash);
  for (sys = SYS_PERISCOPE; sys < DAMAGE_SYSTEM_COUNT; sys = sys + SYS_CONTROL_ROOM) {
    g_status.damaged_systems[sys] = SYSTEM_INTACT;
    draw_damage_panel(&gs->sub,sys);
  }
  g_condition.hull_damage = 0;
  old_torpedoes = (gs->sub).tube_panel.torpedoes;
  loadout_dialog(gs);
  new_torpedoes = (gs->sub).tube_panel.torpedoes;
  (gs->sub).tube_panel.torpedoes = old_torpedoes;
  (gs->sub).damage_flash.kind = FLASH_OFF;
  if ((gs->sub).ships[0].next_waypoint == 0) {
    (gs->sub).ships[0].next_waypoint = 1;
  }
  redraw_all(gs);
  SetPort(port_panel);
  while ((gs->sub).tube_panel.torpedoes < new_torpedoes) {
    torpedoes_p = &(gs->sub).tube_panel.torpedoes;
    *torpedoes_p = *torpedoes_p + 1;
    play_sound((char *)snd_pump);
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
    draw_torpedo_count(&(gs->sub).tube_panel);
    resupply_step_hook_stub(350);
  }
  (gs->sub).tube_panel.torpedoes = new_torpedoes;
  draw_torpedo_count(&(gs->sub).tube_panel);
  EnableItem(menu_special,3);
}
