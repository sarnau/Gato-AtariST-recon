/*
 * radio.c - Radio messages in Morse code, the call for help, and sound
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00022188: radio_message */
/* Print a message, sending it in Morse when sound is on */

bool radio_message(char *text,bool wrap,bool morse)

{
  int key_status;
  Point pt;
  
  while( true ) {
    if (*text == 0) {
      return false;
    }
    key_status = gemdos(Cconis);
    if (key_status != 0) break;
    GetPen(&pt);
    if (((390 < pt.h) && wrap) && (*text == ' ')) {
      MoveTo(3,pt.v + 14);
    }
    if (wrap) {
      DrawChar(*text);
    }
    if (morse) {
      morse_char(*text);
    }
    text = text + 1;
  }
  return true;
}

/* Ghidra address 0x00022244: radio_message_page */
void radio_message_page(char *text,bool wrap,bool morse)

{
  bool send_morse;
  bool aborted;
  int key_status;
  GrafPort *port;
  short key;
  Rect r;
  
  HideCursor();
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(3,20);
  if ((g_status.sound_on == SOUND_OFF) || !morse) {
    send_morse = false;
  }
  else {
    send_morse = true;
  }
  aborted = radio_message("  TO: GROWLER",wrap,send_morse);
  if (!aborted) {
    MoveTo(3,34);
    if ((g_status.sound_on == SOUND_OFF) || !morse) {
      send_morse = false;
    }
    else {
      send_morse = true;
    }
    aborted = radio_message("FROM: COMSUBPAC",wrap,send_morse);
    if (!aborted) {
      MoveTo(11,62);
      if ((g_status.sound_on == SOUND_OFF) || !morse) {
        send_morse = false;
      }
      else {
        send_morse = true;
      }
      radio_message(text,wrap,send_morse);
    }
  }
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
  ShowCursor();
}

/* Ghidra address 0x000223be: radio_message_box */
void radio_message_box(char *text,bool morse)

{
  int stub_ret;
  bool wrap;
  bool send_morse;
  int key_status;
  short key;
  GrafPort *port;
  Rect r;
  
  GetPort(&port);
  SetRect(&r,0,0,639,199);
  SetPort(screen_port);
  EraseRect(&r);
  MoveTo(3,20);
  if (7 < (char)g_status.level) {
    stub_ret = level_passthrough_stub();
    if (stub_ret == 0) {
      wrap = false;
      goto wrap_set;
    }
  }
  wrap = true;
wrap_set:
  if ((g_status.sound_on == SOUND_OFF) || !morse) {
    send_morse = false;
  }
  else {
    send_morse = true;
  }
  radio_message(text,wrap,send_morse);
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
}

/* Ghidra address 0x000224ae: morse_char */
/* Send one character as dots and dashes (table at 0x1A06C) */

void morse_char(char c)

{
  static byte morse_table[44] = { /* 0002a06c; length in the high three bits, followed by dot/dash bits. */
    191,175,167,163,161,160,176,184,188,190,0,0,0,0,0,0,0,
    72,144,148,112,32,132,120,128,64,142,116,136,88,80,124,
    140,154,104,96,48,100,130,108,146,150,152,0
  };
  uint bits;
  uint bits2;
  int j;
  char i;
  
  if ((_ctype[c + 1] & _L) != _NONE) {
    c = c + -0x20;
  }
  if ((_ctype[c + 1] & (_N|_L|_U)) != _NONE) {
    bits = extract_bit_field((char)morse_table[(char)(c + -0x30)],7,3);
    for (i = 0; i < (int)bits; i = i + 1) {
      bits2 = extract_bit_field((char)morse_table[(char)(c + -0x30)],4 - i,1);
      if (bits2 == 0) {
        morse_dot();
      }
      else {
        morse_dash();
      }
      for (j = 0; j < 6000; j = j + 1) {
      }
    }
    for (j = 0; j < 10000; j = j + 1) {
    }
  }
}

/* Ghidra address 0x000228b6: radio_for_help */
/* Special > Radio for help: MAYDAY message, then the subtender (slot 0) gets waypoint 0 = sub
   position - (1800, 1800) and heads there at double speed; it resumes its route at waypoint 1 (seen
   in Hatari) */

void radio_for_help(GameState *gs)

{
  radio_message_box("MAYDAY... MAYDAY... USS GROWLER REQUEST EMERGENCY       ASSISTANCE.",true);
  (gs->sub).ships[0].waypoint_x[0] = (gs->sub).x + -1800;
  (gs->sub).ships[0].waypoint_y[0] = (gs->sub).y + -1800;
  (gs->sub).ships[0].next_waypoint = 0;
}

/* Ghidra address 0x00022990: morse_dot */
void morse_dot(void)

{
  static byte snd_morse_dot[14] = {120,0,0,0,0,0,0,56,15,0,0,0,0,0}; /* 0002a05e; YM2149 register image for play_sound(). */
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dot);
  for (i = 0; i < 9000; i = i + 1) {
  }
  xbios(Giaccess,0,0x88);
  xbios(Giaccess,psg_mixer,0x87);
}

/* Ghidra address 0x00022a0c: morse_dash */
void morse_dash(void)

{
  static byte snd_morse_dash[14] = {120,0,0,0,0,0,0,56,15,0,0,0,0,0}; /* 0002a050; YM2149 register image for play_sound(). */
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dash);
  for (i = 0; i < 18000; i = i + 1) {
  }
  xbios(Giaccess,0,0x88);
  xbios(Giaccess,psg_mixer,0x87);
}

/* Ghidra address 0x00022a86: play_sound */
/* Writes a 14-byte YM2149 register set via XBIOS Giaccess, if sound is on (0x1BAC5) */

void play_sound(char *ym_registers)

{
  int i;
  
  if (g_status.sound_on != SOUND_OFF) {
    for (i = 0; i < 0xe; i = i + 1) {
      xbios(Giaccess,ym_registers[i],i + 0x80);
    }
  }
}
