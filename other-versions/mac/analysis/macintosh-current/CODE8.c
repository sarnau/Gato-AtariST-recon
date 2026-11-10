/*
 * Fresh Ghidra MCP export for CODE8.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE8.bin:00010000 sonar_report ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void sonar_report(GameState *game)

{
  short y2;
  bool bVar1;
  long lVar2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  char acStack_196 [60];
  char acStack_15a [60];
  char acStack_11e [60];
  char acStack_e2 [60];
  char acStack_a6 [60];
  char acStack_6a [60];
  int iStack_2e;
  int iStack_2a;
  int iStack_26;
  int iStack_22;
  int iStack_1e;
  int iStack_1a;
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  iStack_22 = 0;
  iStack_1a = 0;
  iStack_2e = 0;
  iStack_1e = 4000;
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  __m68k_trap(0xa873);
  pGStack_10 = game;
  if (a5_globals_model.game_status.damaged_systems[2] == SYSTEM_INTACT) {
    if ((game->sub).depth.value < 5000) {
      for (iStack_26 = 0; iStack_26 <= (short)(char)(pGStack_10->sub).mission.ship_count;
          iStack_26 = iStack_26 + 1) {
        lVar2 = LMULS(0xf2,iStack_26);
        y2 = *(short *)(lVar2 + extraout_A0 + 0x6a8);
        lVar2 = LMULS(iStack_26,0xf2);
        iStack_2a = distance((pGStack_10->sub).x10,(pGStack_10->sub).y10,
                             *(short *)(lVar2 + extraout_A0_00 + 0x6a6),y2);
        if ((iStack_2a < 0xdac) &&
           (lVar2 = LMULS(iStack_26,0xf2), '\0' < *(char *)(lVar2 + extraout_A0_01 + 0x5e7))) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if ((bVar1) && (iStack_1a = iStack_1a + 1, iStack_2a < iStack_1e)) {
          iStack_1e = iStack_2a;
          iStack_22 = iStack_26;
        }
      }
      if (iStack_1a < 1) {
        strcpy(acStack_a6,s_No_objects_on_the_scope__000109aa);
        acStack_15a[0] = '\0';
        acStack_11e[0] = '\0';
        acStack_e2[0] = '\0';
      }
      else {
        if (iStack_1a < 2) {
          strcpy(acStack_6a,s_object_on_the_scope__Nearest_obj_0001089a);
        }
        else {
          strcpy(acStack_6a,s_objects_on_the_scope__Nearest_ob_000109f8);
        }
        integer_to_string(iStack_1a,acStack_a6);
        strcat(acStack_a6,acStack_6a);
        strcpy(acStack_e2,s_Heading_is_00010938);
        lVar2 = LMULS(iStack_22,0xf2);
        lVar2 = LDIVS(100,*(long *)(lVar2 + extraout_A0_02 + 0x6a2));
        integer_to_string(lVar2,acStack_6a);
        strcpy(acStack_196,s_____00010974);
        strcat(acStack_e2,acStack_6a);
        strcat(acStack_e2,acStack_196);
        strcpy(acStack_11e,s_Speed_is_00010a3e);
        if (a5_globals_model.game_status.detection < 1) {
          iStack_2e = (int)(short)(char)(a5_globals_model.game_status.level +
                                        a5_globals_model.ship_settings.cruise_speed);
        }
        else if (iStack_22 != 0) {
          lVar2 = LMULS(iStack_22,0xf2);
          iStack_2e = (int)(short)(char)(a5_globals_model.game_status.level +
                                        a5_globals_model.ship_settings.battle_speed
                                        [*(byte *)(lVar2 + extraout_A0_03 + 0x6b0)]);
        }
        if ((iStack_22 == 0) &&
           (iStack_2e = (int)(short)(char)(a5_globals_model.ship_settings.cruise_speed +
                                          a5_globals_model.game_status.level),
           (pGStack_10->sub).ships[0].next_waypoint == 0)) {
          iStack_2e = iStack_2e << 1;
        }
        integer_to_string(iStack_2e,acStack_6a);
        strcpy(acStack_196,s_knots____000108c2);
        strcat(acStack_11e,acStack_6a);
        strcat(acStack_11e,acStack_196);
        strcpy(acStack_15a,s_Range_00010aa3);
        integer_to_string(iStack_1e,acStack_6a);
        strcat(acStack_15a,acStack_6a);
        strcpy(acStack_196,s_units__000109c3);
        strcat(acStack_15a,acStack_196);
      }
    }
    else {
      strcpy(acStack_a6,s_Sub_to_deep_for_radar_to_operate_00010a6f);
      acStack_15a[0] = '\0';
      acStack_11e[0] = '\0';
      acStack_e2[0] = '\0';
    }
  }
  else {
    strcpy(acStack_a6,s_Radar_damaged__00010985);
    acStack_15a[0] = '\0';
    acStack_11e[0] = '\0';
    acStack_e2[0] = '\0';
  }
  CtoPStr(acStack_a6);
  CtoPStr(acStack_e2);
  CtoPStr(acStack_11e);
  CtoPStr(acStack_15a);
  __m68k_trap(0xa98b);
  PtoCStr(acStack_a6);
  PtoCStr(acStack_e2);
  PtoCStr(acStack_11e);
  PtoCStr(acStack_15a);
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE8.bin:000103f0 xo_report ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void xo_report(GameState *game)

{
  bool bVar1;
  char acStack_17e [60];
  char acStack_142 [60];
  char acStack_106 [60];
  char acStack_ca [60];
  char acStack_8e [122];
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  __m68k_trap(0xa873);
  acStack_142[0] = '\0';
  acStack_106[0] = '\0';
  acStack_ca[0] = '\0';
  acStack_8e[0] = '\0';
  pGStack_10 = game;
  if ((game->sub).power_flash.count == 0) {
    if ((game->sub).battery.value < 1) {
      strcpy(acStack_8e,s_Battery_dead__000108e2);
    }
    else if ((game->sub).battery.low_level < (game->sub).battery.value) {
      if (a5_globals_model.game_status.damaged_systems[10] != SYSTEM_INTACT) {
        strcpy(acStack_8e,s_Battery_damaged__00010a91);
      }
    }
    else {
      strcpy(acStack_8e,s_Battery_low__00010966);
    }
  }
  else {
    strcpy(acStack_8e,s_Battery_charging__000109e5);
  }
  if ((pGStack_10->sub).fuel.value < 1) {
    strcpy(acStack_ca,s_Fuel_empty__00010959);
  }
  else if (a5_globals_model.game_status.damaged_systems[9] == SYSTEM_INTACT) {
    if ((pGStack_10->sub).fuel.value <= (pGStack_10->sub).fuel.low_level) {
      strcpy(acStack_ca,s_Fuel_low__0001097a);
    }
  }
  else {
    strcpy(acStack_ca,s_Fuel_leaking__000108f1);
  }
  if ((pGStack_10->sub).oxygen.value < 0x2711) {
    strcpy(acStack_106,s_O2_low__00010a21);
  }
  strcat(acStack_8e,acStack_ca);
  strcat(acStack_8e,acStack_106);
  acStack_106[0] = '\0';
  acStack_ca[0] = '\0';
  if (a5_globals_model.game_status.damaged_systems[0xd] != SYSTEM_INTACT) {
    strcpy(acStack_ca,s_Dive_planes_damaged__00010994);
  }
  if (a5_globals_model.game_status.damaged_systems[0xc] != SYSTEM_INTACT) {
    strcpy(acStack_106,s_Rudder_damaged__00010a48);
  }
  strcat(acStack_ca,acStack_106);
  acStack_106[0] = '\0';
  if ((a5_globals_model.game_status.detection < 0x2329) || (29999 < (pGStack_10->sub).depth.value))
  {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((bVar1) && (a5_globals_model.mission_progress.tender_alert == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    strcpy(acStack_106,s_We_ve_been_detected__000108cc);
  }
  else {
    if ((a5_globals_model.game_status.detection < 1) || (29999 < (pGStack_10->sub).depth.value)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (a5_globals_model.mission_progress.tender_alert == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      strcpy(acStack_106,s_We_might_have_lost_them__000109cb);
    }
    else if (29999 < (pGStack_10->sub).depth.value) {
      strcpy(acStack_106,s_Extreme_Pressure_on_outer_hull__00010918);
    }
  }
  if ((a5_globals_model.sub_condition.hull_damage < 1) ||
     (0x13 < a5_globals_model.sub_condition.hull_damage)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    strcpy(acStack_142,s_Sub_lightly_damaged__00010944);
  }
  else {
    if ((a5_globals_model.sub_condition.hull_damage < 0x14) ||
       (0x1d < a5_globals_model.sub_condition.hull_damage)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      strcpy(acStack_142,s_Sub_moderately_damaged__00010900);
    }
    else {
      if ((a5_globals_model.sub_condition.hull_damage < 0x1e) ||
         (0x27 < a5_globals_model.sub_condition.hull_damage)) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        strcpy(acStack_142,s_Sub_heavily_damaged__00010a29);
      }
      else if (0x27 < a5_globals_model.sub_condition.hull_damage) {
        strcpy(acStack_142,s_Extreme_damage_to_sub__00010a58);
      }
    }
  }
  if (((acStack_8e[0] == '\0' && acStack_ca[0] == '\0') && acStack_106[0] == '\0') &&
      acStack_142[0] == '\0') {
    strcpy(acStack_8e,s_All_secure_Captain__00010aaa);
  }
  while (acStack_8e[0] == '\0') {
    strcpy(acStack_8e,acStack_ca);
    strcpy(acStack_ca,acStack_106);
    strcpy(acStack_106,acStack_142);
    acStack_142[0] = '\0';
  }
  strcpy(acStack_17e,acStack_ca);
  strcat(acStack_17e,acStack_106);
  strcat(acStack_17e,acStack_142);
  if (acStack_17e[0] != '\0') {
    while (acStack_ca[0] == '\0') {
      strcpy(acStack_ca,acStack_106);
      strcpy(acStack_106,acStack_142);
      acStack_142[0] = '\0';
    }
  }
  acStack_17e[0] = '\0';
  strcat(acStack_17e,acStack_106);
  strcat(acStack_17e,acStack_142);
  if (acStack_17e[0] != '\0') {
    while (acStack_106[0] == '\0') {
      strcpy(acStack_106,acStack_142);
      acStack_142[0] = '\0';
    }
  }
  CtoPStr(acStack_8e);
  CtoPStr(acStack_ca);
  CtoPStr(acStack_106);
  CtoPStr(acStack_142);
  __m68k_trap(0xa98b);
  PtoCStr(acStack_8e);
  PtoCStr(acStack_ca);
  PtoCStr(acStack_106);
  PtoCStr(acStack_142);
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}


