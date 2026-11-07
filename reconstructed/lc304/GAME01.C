/* GAME.C - the game files of src/, in the original's address order (prepare_lc304.py) */

#include <GATO.H>

/* Ghidra address 0x0001603e: ship_move */
/* One ship's move: waypoints, steering off shoals (away from island_chart_rects' centre, which can
   point at the island), fleeing or hunting the last known position, gunfire, depth charges */

void ship_move(ship,gs)
ShipSlot *ship;
GameState *gs;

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
            DELAY_LOOP(i,6000);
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

/* Ghidra address 0x00016a4c: course_to */
/* Course from one point to another, map units / 10 */

short course_to(x1,y1,x2,y2)
int x1;
int y1;
int x2;
int y2;

{
  int angle;
  
  angle = atan2_deg((short)(y2) - (short)(y1),(short)(x2) - (short)(x1));
  return (short)((short)angle / 4);
}

/* Ghidra address 0x00016a90: isqrt */
/* Integer square root by bisection; stops one short for many perfect squares (399*399 gives 398) */

int isqrt(n)
int n;

{
  int hi;
  int lo;
  int result;
  
  lo = 0;
  if (n < 88001) {
    hi = n;
  }
  else {
    hi = 88000;
  }
  do {
    while (result = (hi + lo) / 2, n < result * result) {
      hi = result + -1;
    }
    lo = result + 1;
  } while (lo * lo < n);
  return result;
}

/* Ghidra address 0x00016b06: distance */
/* Distance between two points of 16-bit (map units / 10) coordinates, via isqrt */

int distance(x1,y1,x2,y2)
int x1;
int y1;
int x2;
int y2;

{
  int root;
  
  root = isqrt(((short)(y2) - (short)(y1)) * ((short)(y2) - (short)(y1)) +
               ((short)(x2) - (short)(x1)) * ((short)(x2) - (short)(x1)));
  return root;
}

/* Ghidra address 0x00016b52: atan_sector */
int atan_sector(ratio)
int ratio;

{
  static short atan_table[91] = { /* 0002a098 */
    32767,32767,29324,19539,14644,11704,9743,8340,7286,6465,
    5807,5268,4818,4435,4107,3822,3571,3349,3152,2974,2813,
    2668,2534,2412,2300,2200,2100,2010,1926,1847,1774,1704,
    1639,1577,1518,1462,1409,1359,1311,1265,1220,1178,1137,
    1098,1060,1024,989,955,922,890,859,829,800,772,744,717,
    691,665,640,615,591,568,544,522,499,477,456,435,414,393,
    373,353,333,313,294,274,255,236,218,199,181,162,144,126,
    108,90,72,54,36,18,0
  };
  short val;
  
  if (ratio < 0) {
    ratio = -ratio;
  }
  val = 0;
  while (ratio < atan_table[val + 1]) {
    val = (val + 1);
  }
  return val << 2;
}

/* Ghidra address 0x00016b9a: atan2_deg */
/* Angle of (dx, dy) in degrees, from a tangent table */

int atan2_deg(dx,dy)
int dx;
int dy;

{
  int iVar1;
  int _dy;
  int _dx;
  short angle;
  
  if (dx < 1) {
    _dx = -dx;
  }
  else {
    _dx = dx;
  }
  if (dy < 1) {
    _dy = -dy;
  }
  else {
    _dy = dy;
  }
  if (_dx < _dy) {
    if (_dx < 400001) {
      iVar1 = atan_sector((_dx << 10) / _dy);
      angle = iVar1;
    }
    else {
      iVar1 = atan_sector(_dx / _dy << 10);
      angle = iVar1;
    }
    angle = 360 - angle;
    iVar1 = angle;
  }
  else if (_dy < 400001) {
    iVar1 = atan_sector((_dy << 10) / _dx);
    angle = iVar1;
  }
  else {
    iVar1 = atan_sector(_dy / _dx << 10);
    angle = iVar1;
  }
  if ((dy < 0) && (-1 < dx)) {
    angle = 1080 - angle;
  }
  if ((-1 < dy) && (dx < 0)) {
    angle = 360 - angle;
  }
  if ((-1 < dy) && (-1 < dx)) {
    angle = angle + 360;
  }
  if ((dy < 0) && (dx < 0)) {
    angle = angle + 1080;
  }
  return (int)angle;
}

/* Ghidra address 0x00016ccc: copy_rect */
void copy_rect(dst,src)
Rect *dst;
Rect *src;

{
  dst->left = src->left;
  dst->top = src->top;
  dst->right = src->right;
  dst->bottom = src->bottom;
}

/* Ghidra address 0x00016cf0: resolve_ship_contacts */
/* Torpedo hits, collisions and the tender resupply check for one ship */

void resolve_ship_contacts(ship,gs)
ShipSlot *ship;
GameState *gs;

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

/* Ghidra address 0x000171fa: remove_mine */
/* Remove mine n from the laid-mine list */

void remove_mine(sub,n)
Sub *sub;
int n;

{
  for (; n < g_condition.mine_slots_used; n = n + 1) {
    sub->laid_mines[n].x10 = sub->laid_mines[n + 1].x10;
    sub->laid_mines[n].y10 = sub->laid_mines[n + 1].y10;
    sub->laid_mines[n].timer = sub->laid_mines[n + 1].timer;
  }
  sub->next_mine_slot = g_condition.mine_slots_used;
  g_condition.mine_slots_used = g_condition.mine_slots_used + -1;
}

/* Ghidra address 0x00017290: draw_crosshair */
/* Periscope crosshair */

void draw_crosshair()

{
  if (g_periscope_mode == VIEW_BRIDGE) {
    return;
  }
  vswr_mode(vdi_handle,MD_REPLACE);
  if (g_status.daytime == NIGHT_TIME) {
    vsl_color(vdi_handle,COLOR_WHITE);
  }
  else {
    vsl_color(vdi_handle,COLOR_BLACK);
  }
  vsl_type(vdi_handle,SOLID);
  MoveTo(267,35);
  LineTo(306,35);
  MoveTo(323,35);
  LineTo(362,35);
  MoveTo(315,30);
  LineTo(315,22);
  MoveTo(307,26);
  LineTo(322,26);
  MoveTo(292,32);
  LineTo(292,38);
  MoveTo(336,38);
  LineTo(336,32);
  MoveTo(280,33);
  LineTo(280,37);
  MoveTo(348,33);
  LineTo(348,37);
  vswr_mode(vdi_handle,MD_REPLACE);
}

/* Ghidra address 0x00017432: draw_dial_digits */
/* A dial's value / 100 as digits in its readout box: depth, speed or heading */

void draw_dial_digits(d)
Dial *d;

{
  char str [10];
  
  SetPort(port_instruments);
  MoveTo(d->text_x,d->text_y);
  DrawNumber(d->value / 100,str);
  DrawString(str);
}

/* Ghidra address 0x0001748c: draw_level_readout */
/* Value / 1000 as digits, plus the low-warning lamp */

void draw_level_readout(g)
LevelGauge *g;

{
  char value_text [10];
  
  SetPort(port_panel);
  MoveTo(g->text_x,g->text_y);
  DrawNumber(g->value / 1000,value_text);
  DrawString(value_text);
  if (g->value < g->low_level) {
    CopyBits(&pic_map_screen,&g->lamp_rect,&lamp_lit);
  }
  else {
    CopyBits(&pic_main_screen,&g->lamp_rect,&lamp_unlit);
  }
}

/* Ghidra address 0x00017532: reverse_string */
void reverse_string(s)
char *s;

{
  int len;
  int i;
  char c;
  
  len = strlen(s);
  for (i = 0; len = len + -1, i < len; i = i + 1) {
    c = s[i];
    s[i] = s[len];
    s[len] = c;
  }
}

/* Ghidra address 0x00017576: DrawNumber */
/* Convert a signed number to decimal in a buffer and draw it */

void DrawNumber(n,buf)
int n;
char *buf;

{
  int last;
  int i;
  char *p;
  int orig;
  
  orig = n;
  if (n < 0) {
    n = -n;
  }
  i = 0;
  do {
    last = i;
    i = last + 1;
    buf[last] = (char)(n % 10) + 48;
    n = n / 10;
  } while (0 < n);
  if (orig < 0) {
    p = buf + i;
    i = last + 2;
    *p = '-';
  }
  buf[i] = 0;
  reverse_string(buf);
}

/* Ghidra address 0x000175e6: draw_view_background */
void draw_view_background(gs)
GameState *gs;

{
  Rect r;
  Sub *sub;
  
  if (g_map_mode == MAIN_SCREEN) {
    xbios(Setscreen,back_screen.fd_addr,-1,-1);
    sub = &gs->sub;
    SetPort(port_view);
    if (g_periscope_mode == VIEW_BRIDGE) {
      draw_sky();
      draw_sea();
    }
    else if (((sub->periscope).up == PERISCOPE_DOWN) || (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED)) {
      SetRect(&r,0,0,639,64);
      vswr_mode(vdi_handle,MD_REPLACE);
      vsf_interior(vdi_handle,FIS_PATTERN);
      vsf_style(vdi_handle,PAT_SHADE_4);
      set_fill_color(COLOR_BLUE);
      FillRect(&r,qd->gray);
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    else {
      draw_sky();
      draw_sea();
      draw_crosshair();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    xbios(Setscreen,phys_screen,-1,-1);
    copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
  }
}

/* Ghidra address 0x00017a08: draw_control_panel */
void draw_control_panel(sub)
Sub *sub;

{
  SetPort(port_panel);
  draw_helm_buttons(&sub->helm);
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->heading);
  }
  draw_level_readout(&sub->battery);
  draw_level_readout(&sub->fuel);
  draw_power_buttons(&sub->power);
  draw_throttle_knob(&sub->throttle);
  (sub->power_flash).count = 0;
  flash_button(&sub->power_flash);
  (sub->damage_flash).count = 0;
  flash_button(&sub->damage_flash);
  draw_periscope_lamp(&sub->periscope);
  draw_periscope_direction_indicator(&sub->periscope);
  draw_tube_panel(&sub->tube_panel);
  draw_oxygen_bar(&sub->oxygen);
}

/* Ghidra address 0x00017b34: draw_helm_buttons */
/* Dive-plane and rudder buttons, lit for the current setting */

void draw_helm_buttons(helm)
Helm *helm;

{
  DivePlanes planes;
  Rudder rudder;
  
  SetPort(port_panel);
  planes = helm->dive_planes;
  if (planes == PLANES_CENTRE) {
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_DOWN) {
    CopyBits(&pic_map_screen,&helm_down_pos,&helm_down_lit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_UP) {
    CopyBits(&pic_map_screen,&helm_up_pos,&helm_up_lit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
  }
  rudder = helm->rudder;
  if (rudder == RUDDER_CENTRE) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_RIGHT) {
    CopyBits(&pic_map_screen,&helm_right_pos,&helm_right_lit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_LEFT) {
    CopyBits(&pic_map_screen,&helm_left_pos,&helm_left_lit);
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
  }
  if ((helm->dive_planes == PLANES_CENTRE) && (helm->rudder == RUDDER_CENTRE)) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_map_screen,&helm_centre_pos,&helm_centre_lit);
  }
  else {
    CopyBits(&pic_main_screen,&helm_centre_pos,&helm_centre_unlit);
  }
}

/* Ghidra address 0x00017da8: draw_throttle_knob */

void draw_throttle_knob(t)
Throttle *t;

{
  int knob_offset;
  Rect r;
  Rect r2;
  int knob_y;
  
  SetRect(&r,15,29,30,33);
  knob_offset = (4 - t->setting) * 7;
  knob_y = knob_offset + 11;
  SetRect(&r2,435,knob_y,450,knob_offset + 15);
  CopyBits(&pic_map_screen,&r2,&r);
}

/* Ghidra address 0x00017e28: draw_sea */
/* Fill the lower part of the view */

void draw_sea()

{
  Rect r;
  
  SetPort(port_view);
  SetRect(&r,0,g_status.horizon_y,639,64);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(&r,qd->gray);
}

/* Ghidra address 0x00017eae: lay_mine */

void lay_mine(tube,sub,x10,y10,tube_no)
TubeSlot *tube;
Sub *sub;
int x10;
int y10;
int tube_no;

{
  short slot;
  byte next_slot;
  
  tube->run_time = 3000;
  tube->active = TUBE_FIRED;
  next_slot = sub->next_mine_slot + 1;
  sub->next_mine_slot = next_slot;
  if (next_slot == 11) {
    sub->next_mine_slot = 1;
  }
  if (g_condition.mine_slots_used < (char)sub->next_mine_slot) {
    g_condition.mine_slots_used = (char)sub->next_mine_slot;
  }
  slot = (char)sub->next_mine_slot;
  sub->laid_mines[slot].timer = 7200;
  sub->laid_mines[slot].x10 = (short)(x10);
  sub->laid_mines[slot].y10 = (short)(y10);
  SetPort(port_panel);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(tube_rects + tube_no,qd->black);
  if (g_map_mode != MAIN_SCREEN) {
    SetPort(port_mine_control);
    InvertRect(mine_rects + tube_no);
  }
}

/* Ghidra address 0x00017fe8: draw_tube_button */
/* Tube number, or M for a tube loaded with a mine */

void draw_tube_button(tp,tube)
TubePanel *tp;
int tube;

{
  char tubes_str [10];
  
  SetPort(port_panel);
  EraseRect(tube_rects + tube);
  MoveTo(tube_rects[tube].left + 9,tube_rects[tube].bottom + -1);
  if (tp->tubes[tube].is_mine == LOAD_TORPEDO) {
    DrawNumber(tube,tubes_str);
    DrawString(tubes_str);
  }
  else {
    if (tube == 10) {
      MoveTo(tube_rects[10].left + 3,tube_rects[10].bottom + -1);
    }
    DrawChar('M');
  }
}

/* Ghidra address 0x000180c8: draw_mines_left */
/* MINES LEFT counter on the mine-control screen */

void draw_mines_left(sub)
Sub *sub;

{
  char mines_str [10];
  
  if (g_periscope_mode == VIEW_BRIDGE) {
    SetPort(port_mine_control);
    EraseRect(&mines_left_rect);
    MoveTo(mines_left_rect.left,mines_left_rect.bottom);
    DrawNumber((char)sub->mines,mines_str);
    DrawString(mines_str);
  }
}

/* Ghidra address 0x00018134: redraw_mines_left */
/* Select the mine-control port and redraw its MINES LEFT counter */
void redraw_mines_left(sub)
Sub *sub;

{
  SetPort(port_mine_control);
  draw_mines_left(sub);
}

/* Ghidra address 0x00018154: draw_sky */
/* Fill the upper part of the view, differently by day and by night */

void draw_sky()

{
  Rect r;
  
  SetRect(&r,0,0,639,g_status.horizon_y + -1);
  if (g_status.daytime == NIGHT_TIME) {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    set_fill_color(COLOR_BLACK);
    FillRect(&r,qd->black);
  }
  else {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    vsf_color(vdi_handle,COLOR_WHITE);
    FillRect(&r,qd->gray);
    vswr_mode(vdi_handle,MD_TRANS);
    vsf_interior(vdi_handle,FIS_PATTERN);
    vsf_style(vdi_handle,PAT_SHADE_4);
    set_fill_color(COLOR_BLUE);
    FillRect(&r,qd->gray);
  }
}

/* Ghidra address 0x0001829a: alert */
/* form_alert with [3][text][OK] */

void alert(text)
char *text;

{
  char alert_str [255];
  
  strcpy(alert_str,"[3][");
  strcat(alert_str,text);
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x000182e6: init_sin_table */
/* Quarter-wave sine table x 10000 at 0x1CFA8 */

void init_sin_table()

{
  sin_table[0] = 0;
  sin_table[1] = 174;
  sin_table[2] = 348;
  sin_table[3] = 523;
  sin_table[4] = 697;
  sin_table[5] = 871;
  sin_table[6] = 1045;
  sin_table[7] = 1218;
  sin_table[8] = 1391;
  sin_table[9] = 1564;
  sin_table[10] = 1736;
  sin_table[0xb] = 1908;
  sin_table[0xc] = 2079;
  sin_table[0xd] = 2249;
  sin_table[0xe] = 2419;
  sin_table[0xf] = 2588;
  sin_table[0x10] = 2756;
  sin_table[0x11] = 2923;
  sin_table[0x12] = 3090;
  sin_table[0x13] = 3255;
  sin_table[0x14] = 3420;
  sin_table[0x15] = 3583;
  sin_table[0x16] = 3746;
  sin_table[0x17] = 3907;
  sin_table[0x18] = 4067;
  sin_table[0x19] = 4226;
  sin_table[0x1a] = 4383;
  sin_table[0x1b] = 4539;
  sin_table[0x1c] = 4694;
  sin_table[0x1d] = 4848;
  sin_table[0x1e] = 4999;
  sin_table[0x1f] = 5150;
  sin_table[0x20] = 5299;
  sin_table[0x21] = 5446;
  sin_table[0x22] = 5591;
  sin_table[0x23] = 5735;
  sin_table[0x24] = 5877;
  sin_table[0x25] = 6018;
  sin_table[0x26] = 6156;
  sin_table[0x27] = 6293;
  sin_table[0x28] = 6427;
  sin_table[0x29] = 6560;
  sin_table[0x2a] = 6691;
  sin_table[0x2b] = 6819;
  sin_table[0x2c] = 6946;
  sin_table[0x2d] = 7071;
  sin_table[0x2e] = 7193;
  sin_table[0x2f] = 7313;
  sin_table[0x30] = 7431;
  sin_table[0x31] = 7547;
  sin_table[0x32] = 7660;
  sin_table[0x33] = 7771;
  sin_table[0x34] = 7880;
  sin_table[0x35] = 7986;
  sin_table[0x36] = 8090;
  sin_table[0x37] = 8191;
  sin_table[0x38] = 8290;
  sin_table[0x39] = 8386;
  sin_table[0x3a] = 8480;
  sin_table[0x3b] = 8571;
  sin_table[0x3c] = 8660;
  sin_table[0x3d] = 8746;
  sin_table[0x3e] = 8829;
  sin_table[0x3f] = 8910;
  sin_table[0x40] = 8987;
  sin_table[0x41] = 9063;
  sin_table[0x42] = 9135;
  sin_table[0x43] = 9205;
  sin_table[0x44] = 9271;
  sin_table[0x45] = 9335;
  sin_table[0x46] = 9396;
  sin_table[0x47] = 9455;
  sin_table[0x48] = 9510;
  sin_table[0x49] = 9563;
  sin_table[0x4a] = 9612;
  sin_table[0x4b] = 9659;
  sin_table[0x4c] = 9702;
  sin_table[0x4d] = 9743;
  sin_table[0x4e] = 9781;
  sin_table[0x4f] = 9816;
  sin_table[0x50] = 9848;
  sin_table[0x51] = 9876;
  sin_table[0x52] = 9902;
  sin_table[0x53] = 9925;
  sin_table[0x54] = 9945;
  sin_table[0x55] = 9961;
  sin_table[0x56] = 9975;
  sin_table[0x57] = 9986;
  sin_table[0x58] = 9993;
  sin_table[0x59] = 9998;
  sin_table[0x5a] = 10000;
}

/* Ghidra address 0x000185be: mission_tick */
/* Clock, time limit, rescue and return-to-allied-waters checks */

void mission_tick(gs)
GameState *gs;

{
  int deadline;
  int tmp;
  Terrain terrain;
  Rect screen;
  bool reload;
  int quadrant;
  int last_tick;
  int now;
  bool before_deadline;
  
  g_last_tick = TickCount();
  last_tick = g_last_tick;
  do {
    while (g_status.sub_afloat != SUB_AFLOAT) {
      if (g_status.sub_afloat == SUB_LOST) {
        show_sub_lost(gs);
        xbios(Giaccess,psg_mixer,0x87);
        reload = confirm_new_game(gs);
        if (!reload) {
          xbios(Giaccess,psg_mixer,0x87);
          restore_palette();
          v_clsvwk(vdi_handle);
          appl_exit();
          exit(0);
        }
        else {
          rsrc_free();
          load_resource_file("gatorsc.rsc");
          init_dialog_states();
          SetRect(&screen,0,0,639,199);
          EraseRect(&screen);
          DrawMenuBar();
          g_status.sub_afloat = SUB_AFLOAT;
          redraw_all(gs);
          g_condition.hull_damage = 0;
          loadout_dialog(gs);
          draw_torpedo_count(&(gs->sub).tube_panel);
          draw_mines_left(&gs->sub);
        }
      }
    }
    now = TickCount();
    if (now - last_tick < 21) {
      g_ship_dt = g_status.time_scale * (now - last_tick);
    }
    else {
      g_ship_dt = g_status.time_scale * 20;
    }
    g_status.alarm_cooldown = g_status.alarm_cooldown - g_ship_dt;
    g_status.attack_cooldown = g_status.attack_cooldown - g_ship_dt;
    g_status.detection = g_status.detection - (now - last_tick);
    if (((14 < (char)(gs->sub).mission.hours) && !(gs->sub).mission.accomplished) &&
       (g_status.suspended == GAME_RUNNING)) {
      tmp = g_progress.mission_clock + (now - last_tick);
                    /* The compiler parks the old clock value in the stack slot of quadrant for the
                       deadline test; quadrant itself is only set further down */
      quadrant = g_progress.mission_clock;
      deadline = (char)(gs->sub).mission.hours * 3600;
      before_deadline = g_progress.mission_clock <= deadline;
      g_progress.mission_clock = tmp;
      if ((before_deadline) && (deadline < tmp)) {
        alert("Your mission time has expired.");
        DisableItem(menu_reports,4);
      }
    }
    last_tick = now;
    if (((((gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5 ==
           (char)(gs->sub).mission.target_quadrant) &&
         ((gs->sub).mission.category == MISSION_RESCUE)) &&
        (((gs->sub).depth.value < 1500 && (g_progress.task_done == TASK_IN_PROGRESS)))) &&
       ((tmp = (char)(gs->sub).mission.hours, tmp < 15 ||
        (g_progress.mission_clock < tmp * 3600)))) {
      terrain = island_at((gs->sub).x / 727 + 22,(gs->sub).y / 1590);
      if (terrain == TERRAIN_SHOAL) {
        g_progress.task_done = TASK_DONE;
        alert("Rescue successful. ");
        alert("Return to allied area");
      }
    }
    if ((g_progress.task_done != TASK_IN_PROGRESS) && !(gs->sub).mission.accomplished) {
      quadrant = (gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5;
      if ((quadrant == 1) || (((quadrant == 2 || (quadrant == 6)) || (quadrant == 7)))) {
        tmp = (char)(gs->sub).mission.hours;
        if ((g_progress.mission_clock < tmp * 3600) || (tmp < 15)) {
          mission_complete(gs);
        }
      }
    }
    handle_event(gs);
    game_tick(gs);
  } while( true );
}

/* Ghidra address 0x000189d2: update_gauges */
/* Depth, speed and heading dials, battery and fuel bars, oxygen */

void update_gauges(sub)
Sub *sub;

{
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->depth);
    draw_dial_value(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->speed);
    draw_dial_value(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->heading);
    draw_dial_value(&sub->heading);
  }
  update_level_readout(&sub->battery);
  update_level_readout(&sub->fuel);
  draw_oxygen_gauge(&sub->oxygen);
}

/* Ghidra address 0x00018a80: draw_dial_value */

void draw_dial_value(d)
Dial *d;

{
  if (d->value / 100 != d->shown_value / 100) {
    SetPort(port_instruments);
    EraseRect(&d->text_rect);
    draw_dial_digits(d);
    d->shown_value = d->value;
  }
}

/* Ghidra address 0x00018ae6: draw_dial_needle */

void draw_dial_needle(d)
Dial *d;

{
  int degrees;
  int degrees_00;
  
  degrees = (d->needle_value * 360) / d->max + 270;
  degrees_00 = (d->value * 360) / d->max + 270;
  if (degrees != degrees_00) {
    SetPort(port_panel);
    vswr_mode(vdi_handle,MD_XOR);
    draw_needle(d->x,d->y,d->needle_length,degrees_00);
    draw_needle(d->x,d->y,d->needle_length,degrees);
    d->needle_value = d->value;
  }
}

/* Ghidra address 0x00018bb8: update_level_readout */
/* Battery or fuel: redraw the figure and lamp when value / 1000 changes */

void update_level_readout(g)
LevelGauge *g;

{
  if (g->value / 1000 != g->shown_value / 1000) {
    SetPort(port_panel);
    EraseRect(&g->bar_rect);
    draw_level_readout(g);
    g->shown_value = g->value;
  }
}

/* Ghidra address 0x00018c22: about_dialog */
void about_dialog()

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_ABOUT);
  /* The original passes a null pointer here (clr.l -(a7)); do_dialog does not read it */
  do_dialog((Dialog *)0x0,&exit_object);
  close_dialog(dlg_mem);
}

/* Ghidra address 0x00018c5c: level_dialog */
/* Select Level, 0-9 into 0x1BACA */

int level_dialog()

{
  int exit_obj;
  short w;
  short h;
  short y;
  short x;
  int obj;
  OBJECT *ob;
  int selected;
  OBJECT *tree;
  
  rsrc_gaddr(R_TREE,1,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  level_choice = exit_obj;
  objc_change(tree,level_choice,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if (level_choice == 9) {
    update_pending = UPDATE_REQUESTED;
    return 0;
  }
  if (level_choice != 8) {
    update_pending = UPDATE_REQUESTED;
    return 1;
  }
  obj = tree->ob_head;
  exit_obj = obj;
  for (; ob = tree + exit_obj, obj <= tree->ob_tail; obj = obj + 1) {
    if ((ob->ob_state & 1) != 0) {
      selected = obj;
    }
    exit_obj = ob->ob_next;
  }
  if (1 < selected) {
    switch(selected) {
    case 2:
      g_status.level = LEVEL_0;
      break;
    case 3:
      g_status.level = LEVEL_5;
      break;
    case 4:
      g_status.level = LEVEL_6;
      break;
    case 5:
      g_status.level = LEVEL_7;
      break;
    case 6:
      g_status.level = LEVEL_8;
      break;
    case 7:
      g_status.level = LEVEL_9;
      break;
    case 8:
      break;
    case 9:
      break;
    case 10:
      g_status.level = LEVEL_1;
      break;
    case 0xb:
      g_status.level = LEVEL_2;
      break;
    case 0xc:
      g_status.level = LEVEL_3;
      break;
    case 0xd:
      g_status.level = LEVEL_4;
    }
  }
  update_pending = UPDATE_REQUESTED;
  return 1;
}

/* Ghidra address 0x00018eee: show_target_book */
/* Ship identification book: PT Boat, Destroyer, Freighter, Troop Carrier, Tanker, Subtender */

void show_target_book()

{
  int key_status;
  short key;
  Rect r;
  GrafPort *port;
  
  HideCursor();
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(265,10);
  DrawString("Target Book");
  SetRect(&r,view_pictures[VIEW_PT_090].frame.left,view_pictures[VIEW_PT_090].frame.top + 20,
          view_pictures[VIEW_PT_090].frame.right,view_pictures[VIEW_PT_090].frame.bottom + 20);
  DrawPicture(view_pictures + VIEW_PT_090,&r);
  MoveTo(12,50);
  DrawString("PT Boat");
  SetRect(&r,view_pictures[VIEW_DESTROYER_090].frame.left + 300,view_pictures[VIEW_DESTROYER_090].frame.top + 16,
          view_pictures[VIEW_DESTROYER_090].frame.right + 300,view_pictures[VIEW_DESTROYER_090].frame.bottom + 16);
  DrawPicture(view_pictures + VIEW_DESTROYER_090,&r);
  MoveTo(320,50);
  DrawString("Destroyer");
  SetRect(&r,view_pictures[VIEW_FREIGHTER_090].frame.left,view_pictures[VIEW_FREIGHTER_090].frame.top + 84,
          view_pictures[VIEW_FREIGHTER_090].frame.right / 2,view_pictures[VIEW_FREIGHTER_090].frame.bottom / 2 + 84);
  DrawPicture(view_pictures + VIEW_FREIGHTER_090,&r);
  MoveTo(12,115);
  DrawString("Freighter");
  SetRect(&r,view_pictures[VIEW_TROOP_CARRIER_090].frame.left + 320,view_pictures[VIEW_TROOP_CARRIER_090].frame.top + 81,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.right / 2 + 320,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.bottom / 2 + 81);
  DrawPicture(view_pictures + VIEW_TROOP_CARRIER_090,&r);
  MoveTo(320,115);
  DrawString("Troop Carrier");
  SetRect(&r,view_pictures[VIEW_TANKER_090].frame.left,view_pictures[VIEW_TANKER_090].frame.top + 147,
          view_pictures[VIEW_TANKER_090].frame.right / 2,view_pictures[VIEW_TANKER_090].frame.bottom / 2 + 147);
  DrawPicture(view_pictures + VIEW_TANKER_090,&r);
  MoveTo(12,180);
  DrawString("Tanker");
  SetRect(&r,view_pictures[VIEW_SUB_TENDER_090].frame.left + 320,view_pictures[VIEW_SUB_TENDER_090].frame.top + 152,
          view_pictures[VIEW_SUB_TENDER_090].frame.right / 2 + 320,
          view_pictures[VIEW_SUB_TENDER_090].frame.bottom / 2 + 152);
  DrawPicture(view_pictures + VIEW_SUB_TENDER_090,&r);
  MoveTo(320,180);
  DrawString("Subtender");
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  SetRect(&r,0,0,640,200);
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  ShowCursor();
}

/* Ghidra address 0x00019346: show_history */
/* Page through the text file H */

void show_history()

{
  int key_status;
  int fd;
  Rect r;
  short key;
  char *mem;
  GrafPort *port;
  
  HideCursor();
  mem = (char *)malloc(0xeca);
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(3,20);
  FSOpen("H",0,&fd);
  FSRead(fd,0xeca,mem);
  show_text_page(mem);
  FSClose(fd);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  free(mem);
  ShowCursor();
}

/* Ghidra address 0x0001945e: mission_time_alert */
/* Mission time: total limit, elapsed, left */

void mission_time_alert(gs)
GameState *gs;

{
  char alert_str [500];
  char time_left_str [99];
  char elapsed_time_str [99];
  char total_time_str [99];
  
  DrawNumber((char)(gs->sub).mission.hours,total_time_str);
  DrawNumber(g_progress.mission_clock / 3600,elapsed_time_str);
  DrawNumber((char)(gs->sub).mission.hours - g_progress.mission_clock / 3600,
             time_left_str);
  strcpy(alert_str,"[0][Mission Time|");
  strcat(alert_str,"Total Limit  ");
  strcat(alert_str,total_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time elapsed ");
  strcat(alert_str,elapsed_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time Left    ");
  strcat(alert_str,time_left_str);
  strcat(alert_str," min");
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x000195c2: show_text_page */
/* Text page with 'press a key to continue' */

int show_text_page(text)
char *text;

{
  int ret;
  Rect r;
  int line_count;
  short key;
  short abort_key;
  Point pt;
  
  line_count = 0;
  key = 0;
  abort_key = 0;
  while( true ) {
    if (*text == 0) {
      MoveTo(215,195);
      DrawString("[press a key to continue]");
      return 0;
    }
    ret = gemdos(Cconis);
    abort_key = ret;
    if (abort_key != 0) break;
    GetPen(&pt);
    if (*text == '\n') {
      MoveTo(3,pt.v + 10);
      line_count = line_count + 1;
      if (0x10 < line_count) {
        MoveTo(140,195);
        DrawString("[press a key to continue or esc to exit]");
        line_count = 0;
        key = 0;
        while (key == 0) {
          ret = gemdos(Cconis);
          key = ret;
        }
        ret = gemdos(Crawcin);
        if ((char)ret == '\x1b') {
          return 1;
        }
        SetRect(&r,0,0,639,199);
        EraseRect(&r);
        MoveTo(3,20);
      }
    }
    else if (*text != 0xd) {
      DrawChar(*text);
    }
    text = text + 1;
  }
  return 1;
}

