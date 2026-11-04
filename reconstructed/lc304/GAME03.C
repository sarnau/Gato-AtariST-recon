/*
 * game.c - Gato game logic and user interface
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. See ../README.md.
 */

#include <GATO.H>

/* Ghidra address 0x0001d004: init_ship_avoidance_island_rects */
/* island_chart_rects: square-pixel island rects (920 map units a pixel) in island_quadrants order,
   used only by ship_move to steer ships off shoals; no ST chart uses this scale (probably the Mac
   version's map) */

void init_ship_avoidance_island_rects()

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

/* Ghidra address 0x0001d21c: init_game_ui_state */
/* Initialize game UI rectangles, island zones, damage flags, and the easter-egg text */

void init_game_ui_state(gs)
GameState *gs;

{
  int i;
  
  (gs->sub).mission.accomplished = true;
  SetRect(tube_rects + 1,326,40,354,47);
  SetRect(tube_rects + 2,356,40,384,47);
  SetRect(tube_rects + 3,386,40,415,47);
  SetRect(tube_rects + 4,326,49,354,56);
  SetRect(tube_rects + 5,356,49,384,56);
  SetRect(tube_rects + 6,386,49,415,56);
  SetRect(tube_rects + 7,326,22,354,29);
  SetRect(tube_rects + 8,356,22,384,29);
  SetRect(tube_rects + 9,326,31,354,38);
  SetRect(tube_rects + 10,356,31,384,38);
  SetRect(&stern_doors_rect,300,26,321,35);
  SetRect(&bow_doors_rect,300,44,321,53);
  strcpy(easter_egg_text,"Nancy - I Love You");
  for (i = 0; i < DAMAGE_SYSTEM_COUNT; i = i + 1) {
    g_status.damaged_systems[i] = SYSTEM_INTACT;
  }
  SetRect(&helm_up_rect,483,8,512,21);
  SetRect(&helm_down_rect,484,40,513,52);
  SetRect(&helm_left_rect,455,22,478,39);
  SetRect(&helm_right_rect,517,23,543,39);
  SetRect(&helm_centre_rect,487,26,509,36);
  SetRect(panel_zones + PANEL_ZONE_TUBES,297,25,415,53);
  SetRect(panel_zones + PANEL_ZONE_THROTTLE,421,7,452,53);
  SetRect(panel_zones + PANEL_ZONE_HELM,454,7,543,53);
  SetRect(panel_zones + PANEL_ZONE_PERISCOPE,546,7,599,30);
  SetRect(panel_zones + PANEL_ZONE_POWER,546,31,599,53);
  SetRect(&helm_up_lit,97,2,132,17);
  SetRect(&helm_down_lit,97,31,132,46);
  SetRect(&helm_left_lit,72,15,100,32);
  SetRect(&helm_right_lit,129,15,159,32);
  SetRect(&helm_centre_lit,101,18,128,30);
  SetRect(&power_button_lit,44,18,57,25);
  SetRect(&lamp_lit,44,6,57,13);
  SetRect(&door_button_lit,11,3,32,14);
  SetRect(&helm_up_unlit,481,149,516,164);
  SetRect(&helm_down_unlit,481,178,516,193);
  SetRect(&helm_left_unlit,456,162,484,179);
  SetRect(&helm_right_unlit,513,162,543,179);
  SetRect(&helm_centre_unlit,485,165,512,177);
  SetRect(&power_button_unlit,298,153,311,160);
  SetRect(&lamp_unlit,298,153,311,160);
  SetRect(&door_button_unlit,300,166,321,175);
  SetRect(&helm_up_pos,481,9,516,24);
  SetRect(&helm_down_pos,481,38,516,53);
  SetRect(&helm_left_pos,456,22,484,39);
  SetRect(&helm_right_pos,513,22,543,39);
  SetRect(&helm_centre_pos,485,25,512,37);
  SetRect(mine_rects + 1,34,22,63,28);
  SetRect(mine_rects + 2,72,22,101,28);
  SetRect(mine_rects + 3,110,22,139,28);
  SetRect(mine_rects + 4,148,22,177,28);
  SetRect(mine_rects + 5,186,22,215,28);
  SetRect(mine_rects + 6,34,35,63,41);
  SetRect(mine_rects + 7,72,35,101,41);
  SetRect(mine_rects + 8,110,35,139,41);
  SetRect(mine_rects + 9,148,35,177,41);
  SetRect(mine_rects + 10,186,35,215,41);
  SetRect(&mines_left_rect,158,51,178,58);
  SetRect(island_rects,76,80,165,135);
  SetRect(island_rects + 1,221,82,311,133);
  SetRect(island_rects + 2,285,88,375,138);
  SetRect(island_rects + 3,1,53,91,103);
  SetRect(island_rects + 4,212,51,303,101);
  SetRect(island_rects + 5,281,59,371,110);
  SetRect(island_rects + 6,14,22,104,72);
  SetRect(island_rects + 7,149,20,239,70);
  SetRect(island_rects + 8,216,21,306,71);
  SetRect(island_rects + 9,1,-13,91,38);
  SetRect(island_rects + 10,145,-14,234,36);
  SetRect(island_rects + 0xb,212,-9,302,41);
}

/* Ghidra address 0x0001db98: init_tender */
/* Ship slot 0: the subtender's route */

void init_tender(gs)
GameState *gs;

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

/* Ghidra address 0x0001dc4e: init_menus */
/* Menu titles and items: Desk, File, Game, ... */

void init_menus()

{
  port_view_alt = create_and_set_port(port_rects + 6,7,2);
  port_map = create_and_set_port(port_rects + 5,6,2);
  port_panel = create_and_set_port(port_rects + 4,5,2);
  port_view = create_and_set_port(port_rects + 3,4,2);
  port_damage = create_and_set_port(port_rects + 2,3,2);
  port_minichart = create_and_set_port(port_rects + 1,2,2);
  port_instruments = create_and_set_port(port_rects,1,2);
  port_mine_control = create_and_set_port(port_rects + 7,8,2);
  port_lower_right = create_and_set_port(port_rects + 8,8,2);
  strcpy(menus[0].title," Desk");
  strcpy(menus[0].items[0].text,"  About Gato");
  menus[0].item_count = 1;
  strcpy(menus[1].title," File");
  strcpy(menus[1].items[0].text,"  New Game");
  strcpy(menus[1].items[0].shortcut,"N");
  strcpy(menus[1].items[1].text,"-");
  strcpy(menus[1].items[2].text,"  Game 1");
  strcpy(menus[1].items[3].text,"  Game 2");
  strcpy(menus[1].items[4].text,"  Game 3");
  strcpy(menus[1].items[5].text,"  Game 4");
  strcpy(menus[1].items[6].text,"  Game 5");
  strcpy(menus[1].items[7].text,"-");
  strcpy(menus[1].items[8].text,"  Quit");
  menus[1].item_count = 9;
  strcpy(menus[2].title," Game");
  strcpy(menus[2].items[0].text,"  Suspend");
  strcpy(menus[2].items[1].text,"  Continue");
  menus[2].item_count = 2;
  strcpy(menus[3].title," Reports");
  strcpy(menus[3].items[0].text,"  Radar");
  strcpy(menus[3].items[0].shortcut,"R");
  strcpy(menus[3].items[1].text,"  Exec");
  strcpy(menus[3].items[1].shortcut,"E");
  strcpy(menus[3].items[2].text,"  TargetBook");
  strcpy(menus[3].items[3].text,"  TimeLeft");
  strcpy(menus[3].items[3].shortcut,"T");
  strcpy(menus[3].items[4].text,"-");
  strcpy(menus[3].items[5].text,"  Captain\'s Log");
  strcpy(menus[3].items[6].text,"  Growler\'s Flag");
  menus[3].item_count = 7;
  strcpy(menus[4].title," Settings");
  strcpy(menus[4].items[0].text,"  Level");
  strcpy(menus[4].items[0].shortcut,"L");
  strcpy(menus[4].items[1].text,"  Sound");
  strcpy(menus[4].items[1].shortcut,"S");
  strcpy(menus[4].items[2].text,"-");
  strcpy(menus[4].items[3].text,"  Day time");
  strcpy(menus[4].items[4].text,"  Night time");
  strcpy(menus[4].items[5].text,"-");
  strcpy(menus[4].items[6].text,"  Submarine");
  strcpy(menus[4].items[7].text,"  Ships");
  menus[4].item_count = 8;
  strcpy(menus[5].title," Mission");
  strcpy(menus[5].items[0].text,"  New Mission");
  strcpy(menus[5].items[0].shortcut,"M");
  strcpy(menus[5].items[1].text,"  View Current");
  strcpy(menus[5].items[1].shortcut,"V");
  strcpy(menus[5].items[2].text,"-");
  strcpy(menus[5].items[3].text,"  Extra Missions...");
  menus[5].item_count = 4;
  strcpy(menus[6].title," Special");
  strcpy(menus[6].items[0].text,"  Rapid Sub");
  strcpy(menus[6].items[0].shortcut,rapid_sub_key);
  strcpy(menus[6].items[1].text,"  History");
  strcpy(menus[6].items[2].text,"  Radio for help");
  menus[6].item_count = 3;
  DisableItem(menu_mission,2);
  DisableItem(menu_settings,5);
  CheckItem(menu_settings,2,1);
  DisableItem(menu_game,2);
}

/* Ghidra address 0x0001e1ca: load_ship_and_island_pictures */
/* Load SHIPS.GEP, C1 and C2 */

void load_ship_and_island_pictures()

{
  char *memptr;
  int fh;
  
  open_and_read_allocated_file(&fh,"ships.gep",&memptr,0xdaf2);
  unpack_picture(&memptr,view_pictures + VIEW_PT_000);
  unpack_picture(&memptr,view_pictures + VIEW_PT_180);
  unpack_picture(&memptr,view_pictures + VIEW_PT_210);
  unpack_picture(&memptr,view_pictures + VIEW_PT_240);
  unpack_picture(&memptr,view_pictures + VIEW_PT_270);
  unpack_picture(&memptr,view_pictures + VIEW_PT_300);
  unpack_picture(&memptr,view_pictures + VIEW_PT_330);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_000);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_090);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_180);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_210);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_240);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_300);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_330);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_000);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_180);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_210);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_240);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_270);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_300);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_330);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_000);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_180);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_210);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_240);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_270);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_300);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_330);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_000);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_180);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_210);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_240);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_270);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_300);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_330);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_000);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_180);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_210);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_240);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_270);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_300);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_330);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q2);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q4);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q5);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q6);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q9);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q10);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q11);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q13);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q14);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q16);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q18);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q19);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q2);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q4);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q5);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q6);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q9);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q10);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q11);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q13);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q14);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q16);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q18);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q19);
  close_file_and_free_buffer(fh,memptr);
  load_gex_picture(&pic_cracked_gauge,"c1");
  load_gex_picture(&pic_cracked_view,"c2");
}

/* Ghidra address 0x0001e64a: generate_mirrored_ship_views */
/* Generate the missing ship aspects from their reflected counterparts */
void generate_mirrored_ship_views()

{
  copy_and_mirror_picture(view_pictures + VIEW_PT_030,view_pictures + VIEW_PT_330);
  copy_and_mirror_picture(view_pictures + VIEW_PT_060,view_pictures + VIEW_PT_300);
  copy_and_mirror_picture(view_pictures + VIEW_PT_090,view_pictures + VIEW_PT_270);
  copy_and_mirror_picture(view_pictures + VIEW_PT_120,view_pictures + VIEW_PT_240);
  copy_and_mirror_picture(view_pictures + VIEW_PT_150,view_pictures + VIEW_PT_210);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_030,view_pictures + VIEW_DESTROYER_330);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_060,view_pictures + VIEW_DESTROYER_300);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_120,view_pictures + VIEW_DESTROYER_240);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_150,view_pictures + VIEW_DESTROYER_210);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_270,view_pictures + VIEW_DESTROYER_090);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_030,view_pictures + VIEW_FREIGHTER_330);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_060,view_pictures + VIEW_FREIGHTER_300);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_090,view_pictures + VIEW_FREIGHTER_270);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_120,view_pictures + VIEW_FREIGHTER_240);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_150,view_pictures + VIEW_FREIGHTER_210);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_030,view_pictures + VIEW_TROOP_CARRIER_330);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_060,view_pictures + VIEW_TROOP_CARRIER_300);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_090,view_pictures + VIEW_TROOP_CARRIER_270);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_120,view_pictures + VIEW_TROOP_CARRIER_240);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_150,view_pictures + VIEW_TROOP_CARRIER_210);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_030,view_pictures + VIEW_TANKER_330);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_060,view_pictures + VIEW_TANKER_300);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_090,view_pictures + VIEW_TANKER_270);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_120,view_pictures + VIEW_TANKER_240);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_150,view_pictures + VIEW_TANKER_210);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_030,view_pictures + VIEW_SUB_TENDER_330);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_060,view_pictures + VIEW_SUB_TENDER_300);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_090,view_pictures + VIEW_SUB_TENDER_270);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_120,view_pictures + VIEW_SUB_TENDER_240);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_150,view_pictures + VIEW_SUB_TENDER_210);
}

/* Ghidra address 0x0001e858: copy_and_mirror_picture */
/* Deep-copy a picture and horizontally mirror its metafile data */
void copy_and_mirror_picture(dst,src)
Picture *dst;
Picture *src;

{
  void *mem;
  
  movmem((char *)src,(char *)dst,0x20);
  mem = malloc(src->size);
  dst->data = mem;
  if (mem == 0) {
    form_alert(1,"[3][no Mem in Flip and copy][OK]");
  }
  movmem(src->data,dst->data,src->size);
  mirror_metafile_horizontally(dst->data);
}

/* Ghidra address 0x0001e8d6: open_and_read_allocated_file */
/* Allocate a buffer, open a file, and read up to n bytes while leaving the file open */
void open_and_read_allocated_file(fd,name,buf,n)
int *fd;
char *name;
void **buf;
uint n;

{
  void *mem;
  int fd_00;
  
  mem = malloc(n);
  *buf = mem;
  fd_00 = open(name,O_RAW|O_RDWR);
  *fd = fd_00;
  read(fd_00,*buf,n);
}

/* Ghidra address 0x0001e91e: unpack_picture */
/* Cut the next metafile (ends in FF FF FF FF) out of a packed file */

void unpack_picture(cursor,pic)
char **cursor;
Picture *pic;

{
  void *mem;
  int bottom;
  int right;
  int left;
  int top;
  int done;
  uint size;
  char *end;
  
  done = 0;
  size = 0;
  while (done == 0) {
    if (**cursor == -1) {
      if ((((*cursor)[1] == -1) && ((*cursor)[2] == -1)) && ((*cursor)[3] == -1)) {
        done = 1;
      }
    }
    size = size + 1;
    *cursor = *cursor + 1;
  }
  size = size + 3;
  *cursor = *cursor + 3;
  mem = malloc(size);
  pic->data = mem;
  if (mem == 0) {
    form_alert(1,"[3][no Mem in unpack][OK]");
  }
  end = *cursor;
  *cursor = end + -size;
  movmem(end + -size,pic->data,size);
  *cursor = *cursor + size;
  pic->size = size;
  swap_word_bytes(pic->data,size);
  metafile_bounds(pic->data,&left,&top,&right,&bottom);
  pic->left = 0;
  pic->top = 0;
  pic->width = right - left;
  pic->height = bottom - top;
  SetRect(&pic->frame,0,0,right - left,bottom - top);
}

/* Ghidra address 0x0001ea76: close_file_and_free_buffer */
/* Close a file and release its associated read buffer */
void close_file_and_free_buffer(fd,buf)
int fd;
void *buf;

{
  close(fd);
  free(buf);
}

/* Ghidra address 0x0001ea96: init_dialog_states */
/* Set the dialogs' radio buttons from the current settings */

void init_dialog_states()

{
  short w;
  short h;
  short y;
  short x;
  OBJECT *tree;
  
  rsrc_gaddr(R_TREE,1,&tree);
  objc_change(tree,2,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,10,&tree);
  objc_change(tree,0x24,0,x,y,w,h,1,0);
  objc_change(tree,0x1f,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x2d,0,x,y,w,h,1,0);
  objc_change(tree,0x15,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0xb,0,x,y,w,h,1,0);
  objc_change(tree,6,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xb,&tree);
  objc_change(tree,0x26,0,x,y,w,h,1,0);
  objc_change(tree,0x21,0,x,y,w,h,1,0);
  objc_change(tree,8,0,x,y,w,h,1,0);
  objc_change(tree,0xc,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0x14,0,x,y,w,h,1,0);
  objc_change(tree,0x18,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x1b,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xc,&tree);
  objc_change(tree,4,0,x,y,w,h,1,0);
}

/* Ghidra address 0x0001ef6a: level_passthrough_stub */
/* The original is a single rts.  Both callers have just loaded g_status.level
   into D0 and only call this function when that byte is at least 8. */

int level_passthrough_stub()

{
  int level;

  level = g_status.level;
  return level;
}

/* Ghidra address 0x0001ef6c: resupply_step_hook_stub */
/* Empty (rts only); called from tender_resupply */

void resupply_step_hook_stub(param_1)
int param_1;

{
}

/* Ghidra address 0x0001ef6e: swap_periscope_target_stub */
/* Empty (rts only). sort_periscope_targets_by_distance calls it to swap entries, so the periscope list is never
   actually sorted */

void swap_periscope_target_stub(param_1,param_2)
int *param_1;
int *param_2;

{
}

/* Ghidra address 0x0001ef70: handle_content_click */
/* Mouse click in a window */

void handle_content_click(window,gs,ev)
GrafPort *window;
GameState *gs;
EventRecord *ev;

{
  bool inside;
  
  inside = PtInRect(&ev->where,port_rects);
  if (inside) {
    sonar_report(gs);
    return;
  }
  inside = PtInRect(&ev->where,port_rects + 4);
  if (inside) {
    SetPort(port_panel);
    click_control_panel(gs,&ev->where);
    return;
  }
  if (g_map_mode == MAP_SCREEN) {
    inside = PtInRect(&ev->where,port_rects + 5);
    if (inside) {
      if ((g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED) && ((gs->sub).depth.value < 1500)) {
        g_periscope_mode = VIEW_BRIDGE;
      }
      else {
        g_periscope_mode = VIEW_PERISCOPE;
      }
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
      return;
    }
    inside = PtInRect(&ev->where,port_rects + 7);
    if (inside) {
      SetPort(port_mine_control);
      toggle_tube_load_from_click(&gs->sub,&ev->where);
      return;
    }
  }
  if (g_map_mode == MAIN_SCREEN) {
    inside = PtInRect(&ev->where,port_rects + 1);
    if (inside) {
      g_map_mode = MAP_SCREEN;
      g_periscope_mode = VIEW_BRIDGE;
      redraw_port(port_mine_control,gs);
      redraw_port(port_map,gs);
      return;
    }
    inside = PtInRect(&ev->where,port_rects + 2);
    if (inside) {
      xo_report(gs);
      return;
    }
    if (g_periscope_mode == VIEW_PERISCOPE) {
      inside = PtInRect(&ev->where,port_rects + 3);
      if (inside && ((gs->sub).depth.value < 1500)) {
        SetPort(port_view);
        g_periscope_mode = VIEW_BRIDGE;
        draw_view_background(gs);
        return;
      }
    }
    else {
      inside = PtInRect(&ev->where,port_rects + 3);
      if (inside) {
        g_periscope_mode = VIEW_PERISCOPE;
        draw_view_background(gs);
        return;
      }
    }
  }
}

/* Ghidra address 0x0001f1dc: click_control_panel */
/* Click on the control panel: speed, rudder, dive, tubes */

void click_control_panel(gs,pt)
GameState *gs;
Point *pt;

{
  bool inside;
  PanelZone candidate;
  PanelZone zone;
  
  GlobalToLocal(pt);
  zone = PANEL_ZONE_NONE;
  for (candidate = PANEL_ZONE_TUBES; candidate < PANEL_ZONE_COUNT;
      candidate = candidate + 1) {
    inside = PtInRect(pt,panel_zones + candidate);
    if (inside) {
      zone = candidate;
    }
  }
  switch(zone) {
  case PANEL_ZONE_TUBES:
    handle_torpedo_panel_click(&gs->sub,pt);
    break;
  case PANEL_ZONE_THROTTLE:
    set_throttle_from_click(&(gs->sub).throttle,pt);
    break;
  case PANEL_ZONE_HELM:
    click_rudder_planes(&gs->sub,pt);
    break;
  case PANEL_ZONE_PERISCOPE:
    handle_periscope_control_click(gs,pt);
    break;
  case PANEL_ZONE_POWER:
    click_power_buttons(&gs->sub,pt);
  }
}

/* Ghidra address 0x0001f2b0: handle_torpedo_panel_click */
/* Toggle a bow/stern door or fire the clicked tube's torpedo or mine */

void handle_torpedo_panel_click(sub,mouse)
Sub *sub;
Point *mouse;

{
  int i;
  bool on_door;
  bool on_tube;
  TubePanel *tp;
  bool now_open;
  char tube;
  
  tp = &sub->tube_panel;
  on_door = PtInRect(mouse,&stern_doors_rect);
  if (on_door && (g_status.damaged_systems[SYS_AFT_TORPEDO] == SYSTEM_INTACT)) {
    now_open = tp->stern_open == DOORS_CLOSED;
    tp->stern_open = now_open;
    if (now_open) {
      CopyBits(&pic_map_screen,&stern_doors_rect,&door_button_lit);
    }
    else {
      CopyBits(&pic_main_screen,&stern_doors_rect,&door_button_unlit);
    }
    play_sound((char *)snd_click);
  }
  on_door = PtInRect(mouse,&bow_doors_rect);
  if (on_door && (g_status.damaged_systems[SYS_FORWARD_TORPEDO] == SYSTEM_INTACT)) {
    now_open = (sub->tube_panel).bow_open == DOORS_CLOSED;
    (sub->tube_panel).bow_open = now_open;
    if (now_open) {
      CopyBits(&pic_map_screen,&bow_doors_rect,&door_button_lit);
    }
    else {
      CopyBits(&pic_main_screen,&bow_doors_rect,&door_button_unlit);
    }
    play_sound((char *)snd_click);
  }
  if ((sub->depth).value < 6000) {
    tube = 0;
    for (i = 1; i < 11; i = i + 1) {
      on_tube = PtInRect(mouse,tube_rects + i);
      if (on_tube) {
        tube = i;
      }
    }
    i = tube;
    if (((i != 0) && (tp->tubes[i].run_time < 1)) &&
       ((((sub->tube_panel).bow_open != DOORS_CLOSED && (i < 7)) ||
        ((tp->stern_open != DOORS_CLOSED && ('\x06' < tube)))))) {
      i = tube;
      if (tp->tubes[i].is_mine == LOAD_TORPEDO) {
        if (0 < (sub->tube_panel).torpedoes) {
          launch_torpedo(sub,tube);
        }
      }
      else {
        lay_mine((sub->tube_panel).tubes + i,sub,sub->x10,sub->y10,i);
      }
    }
  }
}

/* Ghidra address 0x0001f4cc: handle_periscope_control_click */
/* Toggle the periscope or select its direction from the clicked bitmap hotspot */

void handle_periscope_control_click(gs,pt)
GameState *gs;
Point *pt;

{
  bool on_button;
  short color;
  short pel;
  Periscope *periscope;
  PeriscopeDirection old_direction;
  
  periscope = &(gs->sub).periscope;
  old_direction = (gs->sub).periscope.direction;
  on_button = PtInRect(pt,&periscope->button);
  if (!on_button || (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED)) {
    pt->h = pt->h + -546;
    pt->v = pt->v + 55;
    xbios(Setscreen,pic_map_screen.fd_addr,-1,-1);
    v_get_pixel(vdi_handle,pt->h,pt->v,&pel,&color);
    xbios(Setscreen,phys_screen,-1,-1);
    if ((pel == 1) || (pel == 2)) {
      if ((color == 2) && (21 < pt->h)) {
        periscope->direction = LOOK_STARBOARD;
      }
      if ((color == 2) && (pt->h < 21)) {
        periscope->direction = LOOK_PORT;
      }
      if ((color == 3) && (pt->v < 72)) {
        periscope->direction = LOOK_AHEAD;
      }
      if ((color == 3) && (72 < pt->v)) {
        periscope->direction = LOOK_ASTERN;
      }
      if (old_direction != periscope->direction) {
        draw_periscope_direction_indicator(periscope);
        draw_view_background(gs);
        view_count = 0;
      }
    }
  }
  else {
    periscope->up = periscope->up == PERISCOPE_DOWN;
    draw_periscope_lamp(periscope);
    draw_view_background(gs);
  }
}

/* Ghidra address 0x0001f670: click_power_buttons */
/* Electric / off / diesel; diesels only above Diesel Depth and with fuel */

void click_power_buttons(sub,pt)
Sub *sub;
Point *pt;

{
  int button_row;
  
  button_row = (pt->v + -31) / 9;
  if (button_row == 1) {
    (sub->power).mode = PROP_OFF;
    (sub->power_flash).kind = FLASH_OFF;
    flash_button(&sub->power_flash);
  }
  else if (button_row == 0) {
    if ((0 < (sub->battery).value) && (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT)) {
      (sub->power).mode = PROP_ELECTRIC;
      (sub->power_flash).kind = FLASH_OFF;
      flash_button(&sub->power_flash);
    }
  }
  else if (button_row == 2) {
    if (((((sub->depth).value < (char)g_sub_settings.diesel_depth * 1000 + 100) &&
         (0 < (sub->fuel).value)) && (g_status.damaged_systems[SYS_ENGINE_ROOM] == SYSTEM_INTACT)) &&
       (((sub->power).mode = PROP_DIESEL, (sub->battery).value < 1000000 &&
        (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT)))) {
      (sub->power_flash).kind = FLASH_ON;
      flash_button(&sub->power_flash);
    }
  }
  draw_power_buttons(&sub->power);
}

/* Ghidra address 0x0001f772: toggle_tube_load_from_click */
/* Toggle the clicked idle tube between torpedo and mine load */

void toggle_tube_load_from_click(sub,pt)
Sub *sub;
Point *pt;

{
  bool inside;
  int i;
  
  SetPort(port_mine_control);
  GlobalToLocal(pt);
  for (i = 1; i < 11; i = i + 1) {
    inside = PtInRect(pt,mine_rects + i);
    if (inside) {
      vsf_color(vdi_handle,COLOR_BLUE);
      vsf_style(vdi_handle,PAT_SHADE_1);
      vsl_color(vdi_handle,COLOR_BLUE);
      vsm_color(vdi_handle,COLOR_BLUE);
      vsf_interior(vdi_handle,FIS_SOLID);
      if (((sub->tube_panel).tubes[i].is_mine == LOAD_MINE) &&
         ((sub->tube_panel).tubes[i].run_time < 1)) {
        InvertRect(mine_rects + i);
        (sub->tube_panel).tubes[i].is_mine = LOAD_TORPEDO;
        sub->mines = sub->mines + 1;
      }
      else if ((0 < (char)sub->mines) && ((sub->tube_panel).tubes[i].run_time < 1)) {
        InvertRect(mine_rects + i);
        (sub->tube_panel).tubes[i].is_mine = LOAD_MINE;
        sub->mines = sub->mines - 1;
      }
    }
  }
  redraw_mines_left(sub);
  draw_tube_panel(&sub->tube_panel);
}

/* Ghidra address 0x0001f936: click_rudder_planes */
/* Rudder (system 12) and dive-plane (system 13) buttons */

void click_rudder_planes(sub,pt)
Sub *sub;
Point *pt;

{
  bool inside;
  
  if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT) {
    inside = PtInRect(pt,&helm_up_rect);
    if (inside) {
      (sub->helm).dive_planes = PLANES_UP;
      draw_helm_buttons(&sub->helm);
    }
    inside = PtInRect(pt,&helm_down_rect);
    if (inside && !g_status.aground) {
      (sub->helm).dive_planes = PLANES_DOWN;
      draw_helm_buttons(&sub->helm);
    }
  }
  if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT) {
    inside = PtInRect(pt,&helm_left_rect);
    if (inside) {
      (sub->helm).rudder = RUDDER_LEFT;
      draw_helm_buttons(&sub->helm);
    }
    inside = PtInRect(pt,&helm_right_rect);
    if (inside) {
      (sub->helm).rudder = RUDDER_RIGHT;
      draw_helm_buttons(&sub->helm);
    }
  }
  inside = PtInRect(pt,&helm_centre_rect);
  if (inside) {
    if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT) {
      (sub->helm).rudder = RUDDER_CENTRE;
    }
    if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT) {
      (sub->helm).dive_planes = PLANES_CENTRE;
    }
    draw_helm_buttons(&sub->helm);
  }
}

/* Ghidra address 0x0001fa58: set_throttle_from_click */
/* Set the throttle notch from a click and redraw its knob */

void set_throttle_from_click(t,pt)
Throttle *t;
Point *pt;

{
  int old_offset;
  sbyte new_setting;
  Rect r;
  Rect r2;
  int old_knob_y;
  
  new_setting = 4 - (char)((pt->v + -11) / 7);
  t->setting = new_setting;
  if (new_setting != t->shown) {
    old_offset = (4 - t->shown) * 7;
    old_knob_y = old_offset + 11;
    SetRect(&r,435,old_offset + 151,450,old_offset + 155);
    SetRect(&r2,435,old_knob_y,450,old_knob_y + 4);
    CopyBits(&pic_main_screen,&r2,&r);
    draw_throttle_knob(t);
    t->shown = t->setting;
  }
}

/* Ghidra address 0x0001fb28: handle_ctrl_key */
/* Ctrl+key shortcuts select their corresponding menu command. */

void handle_ctrl_key(gs,key)
GameState *gs;
long key;

{
  menu_hit_menu = MENU_NONE;
  switch (key) {
  case CTRL_D:
    menu_hit_menu = MENU_SPECIAL;
    menu_hit_item = 1;
    break;
  case CTRL_V:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 2;
    break;
  case CTRL_M:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 1;
    break;
  case CTRL_S:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 2;
    break;
  case CTRL_L:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 1;
    break;
  case CTRL_T:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 4;
    break;
  case CTRL_E:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 2;
    break;
  case CTRL_R:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 1;
    break;
  case CTRL_Q:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 9;
    break;
  case CTRL_N:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 1;
    break;
  default:
    break;
  }
  if (menu_hit_menu != MENU_NONE) {
    if (menus[menu_hit_menu].disabled[menu_hit_item - 1] == 0) {
      xbios(Giaccess,psg_mixer,0x87);
      handle_menu_command(0,gs);
      if (menu_hit_menu != MENU_MISSION) {
        HiliteMenu(MENU_DESK);
      }
    }
    else {
      menu_hit_menu = MENU_NONE;
    }
  }
}

/* Ghidra address 0x0001fcda: handle_game_key */
/* Keyboard commands: speed, rudder, dive, periscope, radar, tubes, charts */

void handle_game_key(gs,key)
GameState *gs;
char key;

{
  Point click;
  
  if (key < 0x1b) {
    return;
  }
  switch(key) {
  case 0x1b:
    SetPt(&click,305,45);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x1c:
    break;
  case 0x1d:
    break;
  case 0x1e:
    break;
  case 0x1f:
    break;
  case 0x20:
    break;
  case 0x21:
    break;
  case 0x22:
    break;
  case 0x23:
    break;
  case 0x24:
    break;
  case 0x25:
    break;
  case 0x26:
    break;
  case 0x27:
    break;
  case 0x28:
    break;
  case 0x29:
    break;
  case 0x2a:
    break;
  case 0x2b:
    break;
  case 0x2c:
    SetPt(&click,490,45);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x2d:
    SetPt(&click,305,30);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x2e:
    break;
  case 0x2f:
    break;
  case 0x30:
    SetPt(&click,358,35);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x31:
    SetPt(&click,330,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x32:
    SetPt(&click,358,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x33:
    SetPt(&click,389,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x34:
    SetPt(&click,330,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x35:
    SetPt(&click,358,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x36:
    SetPt(&click,389,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x37:
    SetPt(&click,330,28);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x38:
    SetPt(&click,360,27);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x39:
    SetPt(&click,330,35);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x3a:
    break;
  case 0x3b:
    break;
  case 0x3c:
    SetPt(&click,567,22);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x3d:
    break;
  case 0x3e:
    break;
  case 0x3f:
    break;
  case 0x40:
    break;
  case 0x41:
    break;
  case 0x42:
    goto key_b_electric;
  case 0x43:
    goto key_c_bridge;
  case 0x44:
    goto key_d_diesel;
  case 0x45:
    goto key_e_throttle_1;
  case 0x46:
    break;
  case 0x47:
    goto key_g_plot_sub;
  case 0x48:
    break;
  case 0x49:
    SetPt(&click,567,12);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4a:
    SetPt(&click,558,17);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4b:
    SetPt(&click,600,15);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4c:
    SetPt(&click,577,17);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4d:
    goto key_m_map;
  case 0x4e:
    break;
  case 0x4f:
    goto key_o_power_off;
  case 0x50:
    goto key_p_periscope;
  case 0x51:
    goto key_q_reverse;
  case 0x52:
    goto key_r_throttle_2;
  case 0x53:
    goto key_s_plot_tender;
  case 0x54:
    goto key_t_throttle_3;
  case 0x55:
    break;
  case 0x56:
    break;
  case 0x57:
    goto key_w_stop;
  case 0x58:
    break;
  case 0x59:
    goto key_y_throttle_4;
  case 0x5a:
    break;
  case 0x5b:
    break;
  case 0x5c:
    break;
  case 0x5d:
    break;
  case 0x5e:
    break;
  case 0x5f:
    break;
  case 0x60:
    break;
  case 0x61:
    break;
  case 0x62:
key_b_electric:
    SetPt(&click,460,35);
    click_power_buttons(&gs->sub,&click);
    break;
  case 99:
key_c_bridge:
    if ((gs->sub).depth.value < 0x5dc) {
      g_periscope_mode = VIEW_BRIDGE;
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
    }
    break;
  case 100:
key_d_diesel:
    SetPt(&click,460,55);
    click_power_buttons(&gs->sub,&click);
    break;
  case 0x65:
key_e_throttle_1:
    SetPt(&click,360,35);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x66:
    break;
  case 0x67:
key_g_plot_sub:
    plot_sub_on_chart((gs->sub).x,(gs->sub).y);
    break;
  case 0x68:
    break;
  case 0x69:
    SetPt(&click,490,15);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6a:
    SetPt(&click,460,25);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6b:
    SetPt(&click,490,30);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6c:
    SetPt(&click,520,25);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6d:
key_m_map:
    if (g_map_mode == MAIN_SCREEN) {
      g_periscope_mode = VIEW_BRIDGE;
      g_map_mode = MAP_SCREEN;
      redraw_port(port_map,gs);
      redraw_port(port_mine_control,gs);
    }
    break;
  case 0x6e:
    break;
  case 0x6f:
key_o_power_off:
    SetPt(&click,460,45);
    click_power_buttons(&gs->sub,&click);
    break;
  case 0x70:
key_p_periscope:
    if (g_periscope_mode == VIEW_BRIDGE) {
      g_periscope_mode = VIEW_PERISCOPE;
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
    }
    break;
  case 0x71:
key_q_reverse:
    SetPt(&click,360,48);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x72:
key_r_throttle_2:
    SetPt(&click,360,26);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x73:
key_s_plot_tender:
    if (((((gs->sub).ships[0].x / 50000 == (gs->sub).x / 50000) &&
         ((gs->sub).ships[0].y / 50000 == (gs->sub).y / 50000)) || (g_map_mode != MAIN_SCREEN)) &&
       (0 < (gs->sub).ships[0].hit_points)) {
      plot_sub_on_chart((gs->sub).ships[0].x,(gs->sub).ships[0].y);
    }
    break;
  case 0x74:
key_t_throttle_3:
    SetPt(&click,360,20);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x75:
    break;
  case 0x76:
    break;
  case 0x77:
key_w_stop:
    SetPt(&click,360,42);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x78:
    break;
  case 0x79:
key_y_throttle_4:
    SetPt(&click,360,14);
    set_throttle_from_click(&(gs->sub).throttle,&click);
  }
}

/* Ghidra address 0x000205e8: plot_sub_on_chart */

void plot_sub_on_chart(x,y)
int x;
int y;

{
  short py;
  short px;
  short i;
  
  if (g_map_mode == MAIN_SCREEN) {
    SetPort(port_minichart);
    px = ((x % 50000) / 368);
    py = ((y % 50000) / 794);
  }
  else {
    SetPort(port_map);
    px = x / 727 + 22;
    py = (y / 1590);
  }
  vswr_mode(vdi_handle,MD_XOR);
  vsl_type(vdi_handle,SOLID);
  vsl_color(vdi_handle,COLOR_WHITE);
  px = (qd->thePort->portRect).left + px;
  py = (qd->thePort->portRect).top + py;
  for (i = 1; i < 6; i = i + 2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
  for (i = 5; 0 < i; i = i + -2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
}

