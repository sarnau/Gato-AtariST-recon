/*
 * Fresh Ghidra MCP export for CODE7.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE7.bin:00010000 set_dialog_control_value ---- */

// WARNING: Unknown calling convention

void set_dialog_control_value(GrafPort *dialog,short item,short value)

{
  __m68k_trap(0xa98d);
  __m68k_trap(0xa963);
  return;
}



/* ---- CODE7.bin:00010032 handle_menu_command ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_menu_command(int menu_hit,GameState *game)

{
  bool bVar2;
  short sVar1;
  schar sVar3;
  GameState *game_00;
  GrafPort **ppGVar4;
  undefined4 uStack_56;
  code *pcStack_52;
  code *pcStack_4e;
  GrafPort *pGStack_4a;
  GrafPort *pGStack_46;
  GrafPort *pGStack_42;
  GrafPort *pGStack_3e;
  GrafPort *pGStack_3a;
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
      uStack_2a = (code *)0x1006c;
      about_dialog();
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else {
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      __m68k_trap(0xa946);
      __m68k_trap(0xa9b6);
      __m68k_trap(0xa937);
      ppGVar4 = (GrafPort **)((int)&uStack_36 + 2);
    }
  }
  else if (iStack_1e._0_2_ == 0xc9) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (code *)0x100bc;
      bVar2 = confirm_new_game(game);
      uStack_1a = CONCAT11(bVar2,(undefined1)uStack_1a);
      uStack_2a = confirm_new_game;
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
      if (bVar2) {
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        uStack_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0xe6;
        redraw_all(pGStack_10);
        uStack_2e = 1;
        uStack_2d = 0;
        uStack_2c = 0x19ea;
        __m68k_trap(0xa9f1);
        uStack_32 = 1;
        uStack_30 = 0xf4;
        loadout_dialog(pGStack_10);
        uStack_32 = 0x100;
        uStack_30 = 0x1a12;
        __m68k_trap(0xa9f1);
        uStack_36 = (GrafPort *)0x1010a;
        draw_torpedo_count(&(pGStack_10->sub).tube_panel);
        uStack_36 = (GrafPort *)&LAB_0001011a;
        draw_mines_left(&pGStack_10->sub);
        ppGVar4 = (GrafPort **)&uStack_32;
      }
    }
    else if ((((uStack_14._2_2_ == 3) || (uStack_14._2_2_ == 4)) || (uStack_14._2_2_ == 5)) ||
            ((uStack_14._2_2_ == 6 || (uStack_14._2_2_ == 7)))) {
      sVar1 = uStack_14._2_2_ + -2;
      uStack_2a = (code *)0x1012e;
      bVar2 = save_load_dialog(game,sVar1);
      uStack_1a = CONCAT11(bVar2,(undefined1)uStack_1a);
      uStack_2a = save_load_dialog;
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
      if (bVar2) {
        uStack_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0x148;
        redraw_all(pGStack_10);
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_2e;
      }
    }
    else {
      ppGVar4 = (GrafPort **)auStack_26;
      if (uStack_14._2_2_ == 9) {
        uStack_2a = (code *)0x10156;
        quit_dialog();
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_2a;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xca) {
    __m68k_trap(0xa9c2);
    ppGVar4 = (GrafPort **)((int)&uStack_2a + 2);
  }
  else if (iStack_1e._0_2_ == 0xcb) {
    if (uStack_14._2_2_ == 1) {
      a5_globals_model.game_status.suspended = 0xff;
      __m68k_trap(0xa93a);
      __m68k_trap(0xa939);
      ppGVar4 = (GrafPort **)&uStack_32;
    }
    else {
      ppGVar4 = (GrafPort **)auStack_26;
      if (uStack_14._2_2_ == 2) {
        __m68k_trap(0xa93a);
        __m68k_trap(0xa939);
        a5_globals_model.game_status.suspended = 0;
        ppGVar4 = (GrafPort **)&uStack_32;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xcc) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (code *)0x10210;
      sonar_report(game);
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      uStack_2a = (code *)0x10222;
      xo_report(game);
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 3) {
      uStack_2a = (code *)0x10230;
      show_target_book();
      __m68k_trap(0xa9f1);
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 4) {
      uStack_2a = (code *)0x10252;
      mission_time_alert(game);
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 6) {
      uStack_2a = (code *)0x1026c;
      show_captains_log((game->sub).captains_log);
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else {
      ppGVar4 = (GrafPort **)auStack_26;
      if (uStack_14._2_2_ == 7) {
        uStack_2a = (code *)0x1027a;
        show_growlers_flag();
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_2a;
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xcd) {
    if (uStack_14._2_2_ == 1) {
      uStack_2a = (code *)0x102c2;
      level_dialog();
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      a5_globals_model.game_status.sound_on = -(a5_globals_model.game_status.sound_on == 0);
      __m68k_trap(0xa945);
      ppGVar4 = (GrafPort **)&uStack_2e;
    }
    else {
      uStack_2d = (undefined1)a5_globals_model.menus[5];
      uStack_2e = (undefined1)((uint)a5_globals_model.menus[5] >> 8);
      uStack_30 = (undefined2)((uint)a5_globals_model.menus[5] >> 0x10);
      if (uStack_14._2_2_ == 4) {
        a5_globals_model.game_status.daytime = 0xff;
        uStack_2a = (code *)a5_globals_model.menus[5];
        uStack_2c = 4;
        __m68k_trap(0xa93a);
        uStack_32 = 5;
        __m68k_trap(0xa939);
        if (a5_globals_model.periscope_mode) {
          uStack_36 = (GrafPort *)&LAB_00010312;
          draw_view_background(game);
        }
        ppGVar4 = (GrafPort **)&uStack_32;
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          __m68k_trap(0xa873);
          __m68k_trap(0xa8a7);
          __m68k_trap(0xa8a5);
          ppGVar4 = &pGStack_4a;
        }
      }
      else if (uStack_14._2_2_ == 5) {
        a5_globals_model.game_status.daytime = 0;
        uStack_2a = (code *)a5_globals_model.menus[5];
        uStack_2c = 5;
        __m68k_trap(0xa93a);
        uStack_32 = 4;
        __m68k_trap(0xa939);
        uStack_36 = (GrafPort *)0x10366;
        draw_view_background(game);
        if (a5_globals_model.periscope_mode != false) {
          uStack_36 = (GrafPort *)&LAB_00010376;
          draw_view_background(pGStack_10);
        }
        ppGVar4 = (GrafPort **)&uStack_32;
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          __m68k_trap(0xa873);
          __m68k_trap(0xa8a7);
          __m68k_trap(0xa8a5);
          ppGVar4 = &pGStack_4a;
        }
      }
      else if (uStack_14._2_2_ == 7) {
        uStack_2a = (code *)0x103ae;
        sub_settings_dialog();
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_2a;
      }
      else {
        ppGVar4 = (GrafPort **)auStack_26;
        if (uStack_14._2_2_ == 8) {
          uStack_2a = (code *)0x103c0;
          ship_settings_dialog(game);
          __m68k_trap(0xa9f1);
          ppGVar4 = (GrafPort **)&uStack_2a;
        }
      }
    }
  }
  else if (iStack_1e._0_2_ == 0xce) {
    if (uStack_14._2_2_ == 1) {
      if ((char)a5_globals_model.game_status.level < '\x06') {
        __m68k_trap(0xa975);
        uStack_2a = (code *)0x10444;
        sVar1 = LDIVS();
        uStack_2a = (code *)&LAB_00010450;
        start_mission(pGStack_10,sVar1 + 1);
      }
      else {
        __m68k_trap(0xa975);
        uStack_2a = (code *)0x10422;
        sVar1 = LDIVS();
        uStack_2a = (code *)0x1042e;
        start_mission(pGStack_10,sVar1 + 1);
      }
      __m68k_trap(0xa9f1);
      __m68k_trap(0xa14d);
      __m68k_trap(0xa04c);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (uStack_14._2_2_ == 2) {
      uStack_2a = (code *)0x10482;
      radio_message_page((game->sub).mission.orders,true,false);
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
    }
    else if (((((uStack_14._2_2_ == 4) || (uStack_14._2_2_ == 5)) ||
              ((uStack_14._2_2_ == 6 ||
               ((((uStack_14._2_2_ == 7 || (uStack_14._2_2_ == 8)) || (uStack_14._2_2_ == 9)) ||
                ((uStack_14._2_2_ == 10 || (uStack_14._2_2_ == 0xb)))))))) ||
             (uStack_14._2_2_ == 0xc)) || (uStack_14._2_2_ == 0xd)) {
      sVar1 = uStack_14._2_2_ + 7;
      uStack_2a = (code *)0x1049c;
      sVar3 = edit_mission_dialog(game,sVar1);
      uStack_2a = edit_mission_dialog;
      __m68k_trap(0xa9f1);
      ppGVar4 = (GrafPort **)&uStack_2a;
      if ('\0' < sVar3) {
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        uStack_2e = (undefined1)((uint)a5_globals_model.chart_port >> 0x18);
        uStack_2d = (undefined1)((uint)a5_globals_model.chart_port >> 0x10);
        uStack_2c = SUB42(a5_globals_model.chart_port,0);
        __m68k_trap(0xa91f);
        uStack_32 = (undefined2)((uint)a5_globals_model.panel_port >> 0x10);
        uStack_30 = SUB42(a5_globals_model.panel_port,0);
        __m68k_trap(0xa91f);
        uStack_36 = a5_globals_model.chart_port;
        __m68k_trap(0xa922);
        pGStack_3a = (GrafPort *)0x104dc;
        uStack_1a._0_1_ = sVar3;
        redraw_port(a5_globals_model.chart_port,pGStack_10);
        pGStack_3a = a5_globals_model.chart_port;
        __m68k_trap(0xa923);
        pGStack_3e = (GrafPort *)0x104ee;
        redraw_port(a5_globals_model.panel_port,pGStack_10);
        pGStack_3e = a5_globals_model.gauge_text_port;
        __m68k_trap(0xa922);
        pGStack_42 = (GrafPort *)0x10500;
        redraw_port(a5_globals_model.gauge_text_port,pGStack_10);
        pGStack_42 = a5_globals_model.gauge_text_port;
        __m68k_trap(0xa923);
        pGStack_46 = a5_globals_model.gauge_port;
        __m68k_trap(0xa922);
        pGStack_4a = (GrafPort *)0x10518;
        redraw_port(a5_globals_model.gauge_port,pGStack_10);
        pGStack_4a = a5_globals_model.gauge_port;
        __m68k_trap(0xa923);
        pcStack_4e = redraw_port;
        __m68k_trap(0xa9f1);
        a5_globals_model.map_mode = true;
        a5_globals_model.periscope_mode = false;
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
        pcStack_52 = (code *)0x10556;
        edit_mission_ships(pGStack_10,uStack_1a._0_1_,sStack_18 + 7);
        pcStack_52 = edit_mission_ships;
        __m68k_trap(0xa9f1);
        uStack_56 = 0x10564;
        redraw_port(a5_globals_model.chart_port,game_00);
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_56;
      }
    }
    else {
      ppGVar4 = (GrafPort **)auStack_26;
      if (uStack_14._2_2_ == 0xf) {
        uStack_2a = (code *)0x10576;
        extra_missions_dialog(game);
        __m68k_trap(0xa9f1);
        ppGVar4 = (GrafPort **)&uStack_2a;
      }
    }
  }
  else {
    ppGVar4 = (GrafPort **)auStack_26;
    if (iStack_1e._0_2_ == 0xcf) {
      if (uStack_14._2_2_ == 1) {
        a5_globals_model.game_status.time_scale = 0xb - a5_globals_model.game_status.time_scale;
        a5_globals_model.game_status.rapid_sub = -(a5_globals_model.game_status.rapid_sub == 0);
        ppGVar4 = (GrafPort **)&uStack_2e;
        __m68k_trap(0xa945);
      }
      else if (uStack_14._2_2_ == 2) {
        uStack_2a = (code *)0x10622;
        show_history();
        ppGVar4 = (GrafPort **)&uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else if (uStack_14._2_2_ == 3) {
        uStack_2a = (code *)0x10630;
        show_shortcuts();
        ppGVar4 = (GrafPort **)&uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else if (uStack_14._2_2_ == 4) {
        uStack_2a = (code *)0x1063e;
        send_radio_message_dialog();
        ppGVar4 = (GrafPort **)&uStack_2a;
        __m68k_trap(0xa9f1);
      }
      else {
        ppGVar4 = (GrafPort **)auStack_26;
        if (uStack_14._2_2_ == 5) {
          uStack_2a = (code *)0x10650;
          radio_for_help(game);
          ppGVar4 = (GrafPort **)&uStack_2a;
          __m68k_trap(0xa9f1);
        }
      }
    }
  }
  *(undefined2 *)((int)ppGVar4 + -2) = 0;
  __m68k_trap(0xa938);
  return;
}


