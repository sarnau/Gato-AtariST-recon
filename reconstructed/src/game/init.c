/*
 * init.c - Start-up: game and interface state, menus, ship and island pictures
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001d21c: init_game_ui_state */
/* Initialize game UI rectangles, island zones, damage flags, and the easter-egg text */

void init_game_ui_state(GameState *gs)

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

/* Ghidra address 0x0001dc4e: init_menus */
/* Menu titles and items: Desk, File, Game, ... */

void init_menus(void)

{
  static char rapid_sub_key[2] = {'D',0}; /* 00029ee6 */
  static GrafPort *port_view_alt; /* 0002cf34 */
  static GrafPort *port_lower_right; /* 0002cf3c */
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

void load_ship_and_island_pictures(void)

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
void generate_mirrored_ship_views(void)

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
void copy_and_mirror_picture(Picture *dst,Picture *src)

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
void open_and_read_allocated_file(int *fd,char *name,void **buf,uint n)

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

void unpack_picture(char **cursor,Picture *pic)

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
void close_file_and_free_buffer(int fd,void *buf)

{
  close(fd);
  free(buf);
}
