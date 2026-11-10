/*
 * Fresh Ghidra MCP export for CODE7.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE7.bin:00010000 set_dialog_control_value ---- */

// WARNING: Unknown calling convention

void set_dialog_control_value(void *dialog,short item,short value)

{
  __m68k_trap(0xa98d);
  __m68k_trap(0xa963);
  return;
}



/* ---- CODE7.bin:00010032 handle_menu_command ---- */

// WARNING: Unknown calling convention

void handle_menu_command(int menu_hit,GameState *game)

{
  char cVar1;
  long *plVar2;
  undefined4 uStack_56;
  undefined4 uStack_52;
  undefined4 uStack_4e;
  long lStack_4a;
  long lStack_46;
  long lStack_42;
  long lStack_3e;
  long lStack_3a;
  undefined4 uStack_36;
  undefined2 uStack_32;
  undefined2 uStack_30;
  undefined1 uStack_2e;
  undefined1 uStack_2d;
  undefined2 uStack_2c;
  undefined4 uStack_2a;
  undefined1 auStack_26 [8];
  int iStack_1e;
  undefined2 uStack_1a;
  short sStack_18;
  short sStack_16;
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  uStack_1a = 0;
  __m68k_trap(0xa86a);
  iStack_1e._0_2_ = (short)((uint)menu_hit >> 0x10);
  sStack_16 = iStack_1e._0_2_;
  uStack_14._2_2_ = (short)menu_hit;
  sStack_18 = uStack_14._2_2_;
  iStack_1e = menu_hit;
  uStack_14 = menu_hit;
  pGStack_10 = game;
  if (iStack_1e._0_2_ == 200) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (undefined1 *)0x1006c;
      (*pcRam0100191a)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else {
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      __m68k_trap(0xa946);
      __m68k_trap(0xa9b6);
      __m68k_trap(0xa937);
      plVar2 = (long *)((int)&uStack_36 + 2);
    }
  }
  else if (iStack_1e._0_2_ == 0xc9) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (undefined1 *)0x100bc;
      cVar1 = (*pcRam01001962)();
      uStack_1a = CONCAT11(cVar1,(undefined1)uStack_1a);
      uStack_2a = (undefined1 *)0x1001962;
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
      if (cVar1 != '\0') {
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        uStack_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0xe6;
        (*pcRam010019ea)();
        uStack_2e = 1;
        uStack_2d = 0;
        uStack_2c = 0x19ea;
        __m68k_trap(0xa9f1);
        uStack_32 = 1;
        uStack_30 = 0xf4;
        (*pcRam01001a12)();
        uStack_32 = 0x100;
        uStack_30 = 0x1a12;
        __m68k_trap(0xa9f1);
        uStack_36 = (undefined1 *)0x1010a;
        (*pcRam01001642)();
        uStack_36 = &LAB_0001011a;
        (*pcRam0100168a)();
        plVar2 = (long *)&uStack_32;
      }
    }
    else if ((((uStack_14._2_2_ == 3) || (uStack_14._2_2_ == 4)) || (uStack_14._2_2_ == 5)) ||
            ((uStack_14._2_2_ == 6 || (uStack_14._2_2_ == 7)))) {
      uStack_2a = (undefined1 *)0x1012e;
      cVar1 = (*pcRam0100197a)();
      uStack_1a = CONCAT11(cVar1,(undefined1)uStack_1a);
      uStack_2a = (undefined1 *)0x100197a;
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
      if (cVar1 != '\0') {
        uStack_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0x148;
        (*pcRam010019ea)();
        __m68k_trap(0xa9f1);
        plVar2 = (long *)&uStack_2e;
      }
    }
    else {
      plVar2 = (long *)auStack_26;
      if (uStack_14._2_2_ == 9) {
        uStack_2a = (undefined1 *)0x10156;
        (*pcRam0100196a)();
        __m68k_trap(0xa9f1);
        plVar2 = &uStack_2a;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xca) {
    __m68k_trap(0xa9c2);
    plVar2 = (long *)((int)&uStack_2a + 2);
  }
  else if (iStack_1e._0_2_ == 0xcb) {
    if (uStack_14._2_2_ == 1) {
      a5_globals_model.game_status.suspended = 0xff;
      __m68k_trap(0xa93a);
      __m68k_trap(0xa939);
      plVar2 = (long *)&uStack_32;
    }
    else {
      plVar2 = (long *)auStack_26;
      if (uStack_14._2_2_ == 2) {
        __m68k_trap(0xa93a);
        __m68k_trap(0xa939);
        a5_globals_model.game_status.suspended = 0;
        plVar2 = (long *)&uStack_32;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xcc) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (undefined1 *)0x10210;
      (*pcRam01001992)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      uStack_2a = (undefined1 *)0x10222;
      (*pcRam0100199a)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 3) {
      uStack_2a = (undefined1 *)0x10230;
      (*pcRam0100193a)();
      __m68k_trap(0xa9f1);
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 4) {
      uStack_2a = (undefined1 *)0x10252;
      (*pcRam01001932)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 6) {
      uStack_2a = (undefined1 *)0x1026c;
      (*pcRam010019fa)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else {
      plVar2 = (long *)auStack_26;
      if (uStack_14._2_2_ == 7) {
        uStack_2a = (undefined1 *)0x1027a;
        (*pcRam01001a02)();
        __m68k_trap(0xa9f1);
        plVar2 = &uStack_2a;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xcd) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (undefined1 *)0x102c2;
      (*pcRam01001922)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      a5_globals_model.game_status.sound_on = -(a5_globals_model.game_status.sound_on == 0);
      __m68k_trap(0xa945);
      plVar2 = (long *)&uStack_2e;
    }
    else {
      uStack_2d = (undefined1)a5_globals_model.menus[5];
      uStack_2e = (undefined1)((uint)a5_globals_model.menus[5] >> 8);
      uStack_30 = (undefined2)((uint)a5_globals_model.menus[5] >> 0x10);
      if (uStack_14._2_2_ == 4) {
        a5_globals_model.game_status.daytime = 0xff;
        uStack_2a = (undefined1 *)a5_globals_model.menus[5];
        uStack_2c = 4;
        __m68k_trap(0xa93a);
        uStack_32 = 5;
        __m68k_trap(0xa939);
        if (a5_globals_model.periscope_mode) {
          uStack_36 = &LAB_00010312;
          (*pcRam0100172a)();
        }
        plVar2 = (long *)&uStack_32;
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          __m68k_trap(0xa873);
          __m68k_trap(0xa8a7);
          __m68k_trap(0xa8a5);
          plVar2 = &lStack_4a;
        }
      }
      else if (uStack_14._2_2_ == 5) {
        a5_globals_model.game_status.daytime = 0;
        uStack_2a = (undefined1 *)a5_globals_model.menus[5];
        uStack_2c = 5;
        __m68k_trap(0xa93a);
        uStack_32 = 4;
        __m68k_trap(0xa939);
        uStack_36 = (undefined1 *)0x10366;
        (*pcRam0100172a)();
        if (a5_globals_model.periscope_mode != false) {
          uStack_36 = &LAB_00010376;
          (*pcRam0100172a)();
        }
        plVar2 = (long *)&uStack_32;
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          __m68k_trap(0xa873);
          __m68k_trap(0xa8a7);
          __m68k_trap(0xa8a5);
          plVar2 = &lStack_4a;
        }
      }
      else if (uStack_14._2_2_ == 7) {
        uStack_2a = (undefined1 *)0x103ae;
        (*pcRam0100194a)();
        __m68k_trap(0xa9f1);
        plVar2 = &uStack_2a;
      }
      else {
        plVar2 = (long *)auStack_26;
        if (uStack_14._2_2_ == 8) {
          uStack_2a = (undefined1 *)0x103c0;
          (*pcRam01001952)();
          __m68k_trap(0xa9f1);
          plVar2 = &uStack_2a;
        }
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xce) {
    if (uStack_14._2_2_ == 1) {
      if ((char)a5_globals_model.game_status.level < '\x06') {
        __m68k_trap(0xa975);
        uStack_2a = (undefined1 *)0x10444;
        (*pcRam010017c2)();
        uStack_2a = &LAB_00010450;
        (*pcRam010019d2)();
      }
      else {
        __m68k_trap(0xa975);
        uStack_2a = (undefined1 *)0x10422;
        (*pcRam010017c2)();
        uStack_2a = (undefined1 *)0x1042e;
        (*pcRam010019d2)();
      }
      __m68k_trap(0xa9f1);
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      plVar2 = &uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      uStack_2a = (undefined1 *)0x10482;
      (*pcRam010019a2)();
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
    }
    else if (((((uStack_14._2_2_ == 4) || (uStack_14._2_2_ == 5)) ||
              ((uStack_14._2_2_ == 6 ||
               ((((uStack_14._2_2_ == 7 || (uStack_14._2_2_ == 8)) || (uStack_14._2_2_ == 9)) ||
                ((uStack_14._2_2_ == 10 || (uStack_14._2_2_ == 0xb)))))))) ||
             (uStack_14._2_2_ == 0xc)) || (uStack_14._2_2_ == 0xd)) {
      uStack_2a = (undefined1 *)0x1049c;
      cVar1 = (*pcRam010019aa)();
      uStack_1a = CONCAT11(cVar1,(undefined1)uStack_1a);
      uStack_2a = (undefined1 *)0x10019aa;
      __m68k_trap(0xa9f1);
      plVar2 = &uStack_2a;
      if ('\0' < cVar1) {
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        uStack_2e = (undefined1)((uint)a5_globals_model.chart_port >> 0x18);
        uStack_2d = (undefined1)((uint)a5_globals_model.chart_port >> 0x10);
        uStack_2c = (undefined2)a5_globals_model.chart_port;
        __m68k_trap(0xa91f);
        uStack_32 = (undefined2)((uint)a5_globals_model.panel_port >> 0x10);
        uStack_30 = (undefined2)a5_globals_model.panel_port;
        __m68k_trap(0xa91f);
        uStack_36 = (undefined1 *)a5_globals_model.chart_port;
        __m68k_trap(0xa922);
        lStack_3a = 0x104dc;
        (*pcRam010019f2)();
        lStack_3a = a5_globals_model.chart_port;
        __m68k_trap(0xa923);
        lStack_3e = 0x104ee;
        (*pcRam010019f2)();
        lStack_3e = a5_globals_model.gauge_text_port;
        __m68k_trap(0xa922);
        lStack_42 = 0x10500;
        (*pcRam010019f2)();
        lStack_42 = a5_globals_model.gauge_text_port;
        __m68k_trap(0xa923);
        lStack_46 = a5_globals_model.gauge_port;
        __m68k_trap(0xa922);
        lStack_4a = 0x10518;
        (*pcRam010019f2)();
        lStack_4a = a5_globals_model.gauge_port;
        __m68k_trap(0xa923);
        uStack_4e = 0x10019f2;
        __m68k_trap(0xa9f1);
        a5_globals_model.map_mode = true;
        a5_globals_model.periscope_mode = false;
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        uStack_52 = 0x10556;
        (*pcRam010019ca)();
        uStack_52 = 0x10019ca;
        __m68k_trap(0xa9f1);
        uStack_56 = 0x10564;
        (*pcRam010019f2)();
        __m68k_trap(0xa9f1);
        plVar2 = &uStack_56;
      }
    }
    else {
      plVar2 = (long *)auStack_26;
      if (uStack_14._2_2_ == 0xf) {
        uStack_2a = (undefined1 *)0x10576;
        (*pcRam010019ba)();
        __m68k_trap(0xa9f1);
        plVar2 = &uStack_2a;
      }
    }
  }
  else {
    plVar2 = (long *)auStack_26;
    if (iStack_1e._0_2_ == 0xcf) {
      if (uStack_14._2_2_ == 1) {
        a5_globals_model.game_status.time_scale = 0xb - a5_globals_model.game_status.time_scale;
        a5_globals_model.game_status.rapid_sub = -(a5_globals_model.game_status.rapid_sub == 0);
        plVar2 = (long *)&uStack_2e;
        __m68k_trap(0xa945);
      }
      else if (uStack_14._2_2_ == 2) {
        uStack_2a = (undefined1 *)0x10622;
        (*pcRam0100192a)();
        plVar2 = &uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else if (uStack_14._2_2_ == 3) {
        uStack_2a = (undefined1 *)0x10630;
        (*pcRam01001942)();
        plVar2 = &uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else if (uStack_14._2_2_ == 4) {
        uStack_2a = (undefined1 *)0x1063e;
        (*pcRam010019da)();
        plVar2 = &uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else {
        plVar2 = (long *)auStack_26;
        if (uStack_14._2_2_ == 5) {
          uStack_2a = (undefined1 *)0x10650;
          (*pcRam010019c2)();
          plVar2 = &uStack_2a;
          __m68k_trap(0xa9f1);
        }
      }
    }
  }
  *(undefined2 *)((int)plVar2 + -2) = 0;
  __m68k_trap(0xa938);
  return;
}


