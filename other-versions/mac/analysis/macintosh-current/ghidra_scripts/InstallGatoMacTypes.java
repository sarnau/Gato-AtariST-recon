// Installs only layouts corroborated by Macintosh CODE offsets.
// Atari names are used as labels, not as layout authority.
//@category Gato

import java.util.LinkedHashMap;
import java.util.Map;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;

public class InstallGatoMacTypes extends GhidraScript {
    private DataTypeManager dtm;
    private final CategoryPath cat = new CategoryPath("/GatoMac");

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    private DataType b() { return ByteDataType.dataType; }
    private DataType sb() { return SignedByteDataType.dataType; }
    private DataType s() { return ShortDataType.dataType; }
    private DataType us() { return UnsignedShortDataType.dataType; }
    private DataType l() { return LongDataType.dataType; }
    private DataType bool() { return BooleanDataType.dataType; }
    private DataType ptr(DataType target) {
        return new PointerDataType(target, 4, dtm);
    }
    private DataType array(DataType type, int count) {
        return new ArrayDataType(type, count, type.getLength());
    }

    private ghidra.program.model.data.Enum enum8(String name, Object[][] entries) throws Exception {
        return enumeration(name, 1, entries);
    }

    private ghidra.program.model.data.Enum enum16(String name, Object[][] entries) throws Exception {
        return enumeration(name, 2, entries);
    }

    private ghidra.program.model.data.Enum enumeration(String name, int size, Object[][] entries) throws Exception {
        DataType old = dtm.getDataType(cat, name);
        if (old != null) dtm.remove(java.util.Arrays.asList(old), monitor);
        EnumDataType result = new EnumDataType(cat, name, size, dtm);
        for (Object[] entry : entries) {
            result.add((String)entry[0], ((Number)entry[1]).longValue());
        }
        return (ghidra.program.model.data.Enum)dtm.addDataType(result, DataTypeConflictHandler.REPLACE_HANDLER);
    }

    private Structure struct(String name, int size, Object[][] fields) throws Exception {
        DataType old = dtm.getDataType(cat, name);
        if (old != null) dtm.remove(java.util.Arrays.asList(old), monitor);
        StructureDataType result = new StructureDataType(cat, name, size, dtm);
        for (Object[] field : fields) {
            int offset = ((Number)field[0]).intValue();
            DataType type = (DataType)field[1];
            String fieldName = (String)field[2];
            result.replaceAtOffset(offset, type, type.getLength(), fieldName, null);
        }
        return (Structure)dtm.addDataType(result, DataTypeConflictHandler.REPLACE_HANDLER);
    }

    private FunctionDefinition function(String name, DataType result,
            ParameterDefinition... parameters) throws Exception {
        DataType old = dtm.getDataType(cat, name);
        if (old != null) dtm.remove(java.util.Arrays.asList(old), monitor);
        FunctionDefinitionDataType definition =
            new FunctionDefinitionDataType(cat, name, dtm);
        definition.setReturnType(result);
        definition.setArguments(parameters);
        return (FunctionDefinition)dtm.addDataType(
            definition, DataTypeConflictHandler.REPLACE_HANDLER);
    }

    @Override
    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();

        // Remove probe types created while discovering the MCP schema.
        for (String probe : new String[] { "/TestEnum", "/TestStruct", "/TmpStruct" }) {
            DataType old = dtm.getDataType(probe);
            if (old != null) dtm.remove(java.util.Arrays.asList(old), monitor);
        }

        ghidra.program.model.data.Enum missionCategory = enum8("MissionCategory", new Object[][] {
            {"MISSION_DESTROY", 1}, {"MISSION_RESCUE", 2}, {"MISSION_MINE", 3}
        });
        ghidra.program.model.data.Enum shipClass = enum8("ShipClass", new Object[][] {
            {"PT_BOAT", 0}, {"DESTROYER", 1}, {"FREIGHTER", 2},
            {"TROOP_CARRIER", 3}, {"TANKER", 4}, {"SUB_TENDER", 5}
        });
        ghidra.program.model.data.Enum shipArmament = enum8("ShipArmament", new Object[][] {
            {"SHIP_UNARMED", 0}, {"SHIP_ARMED", 255}
        });
        ghidra.program.model.data.Enum tubeDoors = enum8("TubeDoors", new Object[][] {
            {"DOORS_CLOSED", 0}, {"DOORS_OPEN", 255}
        });
        ghidra.program.model.data.Enum tubeActive = enum8("TubeActive", new Object[][] {
            {"TUBE_IDLE", 0}, {"TUBE_FIRED", 255}
        });
        ghidra.program.model.data.Enum tubeLoad = enum8("TubeLoad", new Object[][] {
            {"LOAD_TORPEDO", 0}, {"LOAD_MINE", 1}
        });
        ghidra.program.model.data.Enum periscopeState = enum8("PeriscopeState", new Object[][] {
            {"PERISCOPE_DOWN", 0}, {"PERISCOPE_UP", 255}
        });
        ghidra.program.model.data.Enum periscopeDirection = enum8("PeriscopeDirection", new Object[][] {
            {"LOOK_AHEAD", 0}, {"LOOK_STARBOARD", 1}, {"LOOK_ASTERN", 2}, {"LOOK_PORT", 3}
        });
        ghidra.program.model.data.Enum divePlanes = enum8("DivePlanes", new Object[][] {
            {"PLANES_UP", -1}, {"PLANES_CENTRE", 0}, {"PLANES_DOWN", 1}
        });
        ghidra.program.model.data.Enum rudder = enum8("Rudder", new Object[][] {
            {"RUDDER_LEFT", -1}, {"RUDDER_CENTRE", 0}, {"RUDDER_RIGHT", 1}
        });
        ghidra.program.model.data.Enum propulsion = enum8("Propulsion", new Object[][] {
            {"PROP_ELECTRIC", 0}, {"PROP_OFF", 1}, {"PROP_DIESEL", 2}
        });
        ghidra.program.model.data.Enum radarPower = enum8("RadarPower", new Object[][] {
            {"RADAR_OFF", 0}, {"RADAR_ON", 255}
        });
        ghidra.program.model.data.Enum flashKind = enum8("FlashKind", new Object[][] {
            {"FLASH_OFF", 1}, {"FLASH_ON", 0xff}
        });
        ghidra.program.model.data.Enum eventWhat = enum16("EventWhat", new Object[][] {
            {"nullEvent", 0}, {"mouseDown", 1}, {"mouseUp", 2}, {"keyDown", 3},
            {"autoKey", 5}, {"updateEvt", 6}, {"diskEvt", 7}, {"activateEvt", 8}
        });
        ghidra.program.model.data.Enum damageSystem = enum8("DamageSystem", new Object[][] {
            {"SYS_PERISCOPE", 0}, {"SYS_CONTROL_ROOM", 1}, {"SYS_RADAR", 2},
            {"SYS_SPEED_GAUGE", 3}, {"SYS_DEPTH_GAUGE", 4}, {"SYS_HEADING_GAUGE", 5},
            {"SYS_AFT_TORPEDO", 6}, {"SYS_FORWARD_TORPEDO", 7}, {"SYS_RADIO", 8},
            {"SYS_FUEL_TANK", 9}, {"SYS_BATTERY", 10}, {"SYS_ENGINE_ROOM", 11},
            {"SYS_RUDDER", 12}, {"SYS_DIVE_PLANES", 13}
        });
        ghidra.program.model.data.Enum damageState = enum8("DamageState", new Object[][] {
            {"SYSTEM_INTACT", 0}, {"SYSTEM_DAMAGED", 255}
        });
        ghidra.program.model.data.Enum hitResult = enum8("HitResult", new Object[][] {
            {"HIT_DAMAGED", 0}, {"HIT_SUNK", 255}
        });
        ghidra.program.model.data.Enum taskState = enum8("TaskState", new Object[][] {
            {"TASK_IN_PROGRESS", 0}, {"TASK_DONE", 255}
        });
        ghidra.program.model.data.Enum subStatus = enum8("SubStatus", new Object[][] {
            {"SUB_LOST", 0}, {"SUB_AFLOAT", 3}
        });
        ghidra.program.model.data.Enum panelClickZone = enum16("PanelClickZone", new Object[][] {
            {"PANEL_ZONE_TORPEDO", 0}, {"PANEL_ZONE_THROTTLE", 1},
            {"PANEL_ZONE_HELM", 2}, {"PANEL_ZONE_PERISCOPE", 3},
            {"PANEL_ZONE_POWER", 4}
        });
        ghidra.program.model.data.Enum menuCommandId = enum16("MenuCommandId", new Object[][] {
            {"MENU_APPLE", 200}, {"MENU_GAME", 201}, {"MENU_EDIT", 202},
            {"MENU_SUSPEND", 203}, {"MENU_REPORTS", 204},
            {"MENU_SETTINGS", 205}, {"MENU_MISSION", 206},
            {"MENU_SPECIAL", 207}
        });
        ghidra.program.model.data.Enum dialogResourceId = enum16("DialogResourceId", new Object[][] {
            {"DIALOG_ABOUT", 257}, {"DIALOG_LEVEL", 301},
            {"DIALOG_CAPTAINS_LOG", 2001}, {"DIALOG_XO_REPORT", 2002},
            {"DIALOG_SONAR_REPORT", 2004}, {"DIALOG_HISTORY_FIRST", 2020},
            {"DIALOG_RADIO", 2300}, {"DIALOG_SAVE_LOAD", 5000},
            {"DIALOG_NEW_GAME", 5001}, {"DIALOG_QUIT", 5003},
            {"DIALOG_MISSION_EDITOR", 5010}, {"DIALOG_SUB_SETTINGS", 5110},
            {"DIALOG_SHIP_SETTINGS", 5210}, {"DIALOG_MISSION_TIME", 5310},
            {"DIALOG_GROWLERS_FLAG", 5410}, {"DIALOG_LOADOUT", 5510},
            {"DIALOG_EXTRA_MISSIONS", 5610}, {"DIALOG_SHIP_EDITOR", 5710},
            {"DIALOG_ALERT", 7000}
        });
        ghidra.program.model.data.Enum pictureResourceId = enum16("PictureResourceId", new Object[][] {
            {"PICTURE_RADAR", 1}, {"PICTURE_DAMAGE_WINDOW", 3},
            {"PICTURE_LEFT_PERISCOPE_PANEL", 4}, {"PICTURE_RIGHT_PERISCOPE_PANEL", 5},
            {"PICTURE_LEFT_INSTRUMENT_PANEL", 6}, {"PICTURE_RIGHT_INSTRUMENT_PANEL", 7},
            {"PICTURE_SPECTRUM_HOLOBYTE", 20}, {"PICTURE_PRESENTS", 21},
            {"PICTURE_GATO_TITLE", 22}, {"PICTURE_MINE_WINDOW", 32},
            {"PICTURE_THROTTLE_HANDLE", 91}, {"PICTURE_THROTTLE_BACKGROUND", 92},
            {"PICTURE_PERISCOPE_DOWN", 93}, {"PICTURE_PERISCOPE_UP", 94},
            {"PICTURE_OXYGEN_MARKER", 95}, {"PICTURE_PERISCOPE_FORWARD", 96},
            {"PICTURE_PERISCOPE_RIGHT", 97}, {"PICTURE_PERISCOPE_AFT", 98},
            {"PICTURE_PERISCOPE_LEFT", 99}, {"PICTURE_CHART_QUADRANT_BASE", 400},
            {"PICTURE_CRACKED_GAUGE", 1111}, {"PICTURE_CRACKED_PERISCOPE", 1112},
            {"PICTURE_SHORTCUTS", 1113}, {"PICTURE_PT_BOAT_BASE", 2000},
            {"PICTURE_DESTROYER_BASE", 2100}, {"PICTURE_FREIGHTER_BASE", 2200},
            {"PICTURE_TROOP_CARRIER_BASE", 2300}, {"PICTURE_TANKER_BASE", 2400},
            {"PICTURE_SUB_TENDER_BASE", 2500}
        });

        function("JAdrDiskProc", VoidDataType.dataType,
            new ParameterDefinitionImpl("disk_register", s(), null));
        function("JRdAddrProc", s());

        Structure point = struct("Point", 4, new Object[][] {
            {0, s(), "v"}, {2, s(), "h"}
        });
        Structure rect = struct("Rect", 8, new Object[][] {
            {0, s(), "top"}, {2, s(), "left"}, {4, s(), "bottom"}, {6, s(), "right"}
        });
        Structure eventRecord = struct("EventRecord", 16, new Object[][] {
            {0, eventWhat, "what"}, {2, l(), "message"}, {6, l(), "when"},
            {10, point, "where"}, {14, s(), "modifiers"}
        });
        Structure dateTimeRec = struct("DateTimeRec", 14, new Object[][] {
            {0, s(), "year"}, {2, s(), "month"}, {4, s(), "day"},
            {6, s(), "hour"}, {8, s(), "minute"}, {10, s(), "second"},
            {12, s(), "day_of_week"}
        });
        Structure bitMap = struct("BitMap", 14, new Object[][] {
            {0, l(), "base_addr"}, {4, s(), "row_bytes"}, {6, rect, "bounds"}
        });
        // Original monochrome QuickDraw GrafPort.  The offsets and 108-byte
        // size follow the two-byte-packed Macintosh Toolbox declaration used
        // by Mac C; WindowPtr and DialogPtr are aliases of GrafPort * here.
        Structure grafPort = struct("GrafPort", 108, new Object[][] {
            {0, s(), "device"}, {2, bitMap, "port_bits"},
            {16, rect, "port_rect"},
            {24, ptr(ptr(CharDataType.dataType)), "visible_region"},
            {28, ptr(ptr(CharDataType.dataType)), "clip_region"},
            {32, array(b(), 8), "background_pattern"},
            {40, array(b(), 8), "fill_pattern"},
            {48, point, "pen_location"}, {52, point, "pen_size"},
            {56, s(), "pen_mode"}, {58, array(b(), 8), "pen_pattern"},
            {66, s(), "pen_visible"}, {68, s(), "text_font"},
            {70, b(), "text_face"}, {71, b(), "text_filler"},
            {72, s(), "text_mode"}, {74, s(), "text_size"},
            {76, l(), "extra_space"}, {80, l(), "foreground_color"},
            {84, l(), "background_color"}, {88, s(), "color_bit"},
            {90, s(), "pattern_stretch"},
            {92, ptr(ptr(CharDataType.dataType)), "saved_picture"},
            {96, ptr(ptr(CharDataType.dataType)), "saved_region"},
            {100, ptr(ptr(CharDataType.dataType)), "saved_polygon"},
            {104, ptr(VoidDataType.dataType), "graf_procs"}
        });
        Structure picture = struct("Picture", 10, new Object[][] {
            {0, s(), "pic_size"}, {2, rect, "pic_frame"}
        });
        Structure ioParam = struct("IOParam", 50, new Object[][] {
            {0, ptr(VoidDataType.dataType), "q_link"}, {4, s(), "q_type"},
            {6, s(), "io_trap"}, {8, ptr(VoidDataType.dataType), "io_cmd_addr"},
            {12, ptr(VoidDataType.dataType), "io_completion"},
            {16, s(), "io_result"}, {18, ptr(CharDataType.dataType), "io_name_ptr"},
            {22, s(), "io_vref_num"}, {24, s(), "io_ref_num"},
            {26, b(), "io_vers_num"}, {27, b(), "io_permssn"},
            {28, ptr(VoidDataType.dataType), "io_misc"},
            {32, ptr(VoidDataType.dataType), "io_buffer"},
            {36, l(), "io_req_count"}, {40, l(), "io_act_count"},
            {44, s(), "io_pos_mode"}, {46, l(), "io_pos_offset"}
        });
        Structure cntrlParam = struct("CntrlParam", 50, new Object[][] {
            {0, ptr(VoidDataType.dataType), "q_link"}, {4, s(), "q_type"},
            {6, s(), "io_trap"}, {8, ptr(VoidDataType.dataType), "io_cmd_addr"},
            {12, ptr(VoidDataType.dataType), "io_completion"},
            {16, s(), "io_result"}, {18, ptr(CharDataType.dataType), "io_name_ptr"},
            {22, s(), "io_vref_num"}, {24, s(), "io_cref_num"},
            {26, s(), "cs_code"}, {28, array(s(), 11), "cs_param"}
        });
        Structure ioParamHeader = struct("IOParamHeader", 26, new Object[][] {
            {0, ptr(VoidDataType.dataType), "q_link"}, {4, s(), "q_type"},
            {6, s(), "io_trap"}, {8, ptr(VoidDataType.dataType), "io_cmd_addr"},
            {12, ptr(VoidDataType.dataType), "io_completion"},
            {16, s(), "io_result"}, {18, ptr(CharDataType.dataType), "io_name_ptr"},
            {22, s(), "io_vref_num"}, {24, s(), "io_ref_num"}
        });
        Structure ioOpenParam = struct("IOOpenParam", 32, new Object[][] {
            {0, ioParamHeader, "header"}, {26, b(), "io_vers_num"},
            {27, b(), "io_permssn"}, {28, ptr(VoidDataType.dataType), "io_misc"}
        });
        Structure soundRecordHeader = struct("SoundRecordHeader", 2, new Object[][] {
            {0, us(), "byte_count"}
        });
        Structure soundRecord16 = struct("SoundRecord16", 16, new Object[][] {
            {0, soundRecordHeader, "header"}, {2, array(b(), 14), "commands"}
        });
        Structure soundRecord22 = struct("SoundRecord22", 22, new Object[][] {
            {0, soundRecordHeader, "header"}, {2, array(b(), 20), "commands"}
        });
        Structure soundRecord226 = struct("SoundRecord226", 226, new Object[][] {
            {0, soundRecordHeader, "header"}, {2, array(b(), 224), "commands"}
        });
        Structure soundRecord264 = struct("SoundRecord264", 264, new Object[][] {
            {0, soundRecordHeader, "header"}, {2, array(b(), 262), "commands"}
        });
        Structure soundRecord520 = struct("SoundRecord520", 520, new Object[][] {
            {0, soundRecordHeader, "header"}, {2, array(b(), 518), "commands"}
        });
        Structure sonyVars = struct("SonyVarsRec", 0x310, new Object[][] {
            {0x12, s(), "current_drive"}
        });
        Structure sonyReadParameterBlock = struct("SonyReadParameterBlock", 64, new Object[][] {
            {0, ptr(VoidDataType.dataType), "io_link"},
            {4, b(), "io_type"}, {6, s(), "io_trap"},
            {8, ptr(VoidDataType.dataType), "io_command_address"},
            {12, ptr(VoidDataType.dataType), "io_completion"},
            {16, s(), "io_result"},
            {18, ptr(CharDataType.dataType), "io_name"},
            {22, s(), "drive_number"}, {24, s(), "driver_ref_num"},
            {32, ptr(VoidDataType.dataType), "buffer"},
            {36, l(), "request_count"}, {40, l(), "actual_count"},
            {44, s(), "position_mode"}, {46, l(), "position_offset"}
        });
        Structure mineSlot = struct("MineSlot", 12, new Object[][] {
            {0, l(), "timer"}, {4, l(), "x10"}, {8, l(), "y10"}
        });
        Structure tubeSlot = struct("TubeSlot", 38, new Object[][] {
            {0, tubeActive, "active"}, {1, tubeLoad, "load"},
            {2, s(), "x10"}, {4, s(), "y10"}, {6, l(), "mine_delay"},
            {10, l(), "heading"},
            {14, l(), "run_time"}, {18, l(), "x"}, {22, l(), "y"},
            {26, rect, "rect"}, {34, s(), "text_y"}, {36, s(), "text_x"}
        });
        Structure tubePanel = struct("TubePanel", 452, new Object[][] {
            {0, tubeDoors, "stern_open"}, {1, tubeDoors, "bow_open"},
            {2, l(), "torpedoes"}, {6, array(tubeSlot, 11), "tubes"},
            {424, s(), "torpedo_text_y"}, {426, s(), "torpedo_text_x"},
            {428, rect, "stern_door_lamp"}, {436, rect, "bow_door_lamp"},
            {444, rect, "torpedo_count_rect"}
        });
        Structure dial = struct("Dial", 38, new Object[][] {
            {0, l(), "needle_value"}, {4, l(), "shown_value"}, {8, l(), "max"},
            {12, l(), "needle_length"}, {16, l(), "value"}, {20, s(), "y"},
            {22, s(), "x"}, {24, s(), "text_y"}, {26, s(), "text_x"},
            {28, rect, "text_rect"}, {36, array(b(), 2), "opaque_024"}
        });
        Structure periscope = struct("Periscope", 10, new Object[][] {
            {0, rect, "button"}, {8, periscopeState, "up"}, {9, periscopeDirection, "direction"}
        });
        Structure throttle = struct("Throttle", 2, new Object[][] {
            {0, sb(), "setting"}, {1, sb(), "shown"}
        });
        Structure helm = struct("Helm", 10, new Object[][] {
            {0, divePlanes, "dive_planes"}, {1, rudder, "rudder"},
            {2, rect, "centered_lamp"}
        });
        Structure levelGauge = struct("LevelGauge", 32, new Object[][] {
            {0, l(), "value"}, {4, l(), "shown_value"}, {8, l(), "low_level"},
            {12, rect, "bar_rect"}, {20, rect, "lamp_rect"},
            {28, s(), "text_y"}, {30, s(), "text_x"}
        });
        Structure oxygenGauge = struct("OxygenGauge", 16, new Object[][] {
            {0, l(), "value"}, {4, l(), "shown_value"}, {8, rect, "lamp_rect"}
        });
        Structure powerPanel = struct("PowerPanel", 34, new Object[][] {
            {0, array(rect, 3), "buttons"}, {24, array(b(), 8), "opaque_018"},
            {32, propulsion, "mode"}, {33, b(), "opaque_021"}
        });
        Structure flash = struct("Flash", 10, new Object[][] {
            {0, flashKind, "kind"}, {1, b(), "count"}, {2, rect, "rect"}
        });
        Structure subSettings = struct("SubSettings", 11, new Object[][] {
            {0, sb(), "acceleration"}, {1, sb(), "turn_rate"},
            {2, sb(), "dive_rate"}, {3, sb(), "battery"},
            {4, sb(), "fuel"}, {5, sb(), "oxygen"},
            {6, sb(), "torpedo_speed"}, {7, sb(), "diesel_depth"},
            {8, sb(), "unused_008"}, {9, sb(), "hull_strength"},
            {10, sb(), "unused_00a"}
        });
        Structure shipSettings = struct("ShipSettings", 18, new Object[][] {
            {0, sb(), "turn_rate"}, {1, sb(), "cruise_speed"},
            {2, array(b(), 5), "battle_speed"},
            {7, array(b(), 5), "aggressive"},
            {12, array(b(), 5), "hull_hardness"}, {17, b(), "padding_011"}
        });
        Structure missionProgress = struct("MissionProgress", 26, new Object[][] {
            {0, l(), "mission_clock"}, {4, l(), "destroy_done"},
            {8, l(), "rescue_done"}, {12, l(), "mine_done"},
            {16, l(), "mission_count"}, {20, l(), "tender_alert"},
            {24, taskState, "task_done"}, {25, b(), "padding_019"}
        });
        Structure subCondition = struct("SubCondition", 40, new Object[][] {
            {0, l(), "hull_damage"}, {4, l(), "pressure_strain"},
            {8, l(), "mine_slots_used"}, {12, array(l(), 7), "unused"}
        });
        Structure gameStatus = struct("GameStatus", 52, new Object[][] {
            {0, l(), "alarm_cooldown"}, {4, l(), "detection"},
            {8, l(), "attack_cooldown"}, {12, l(), "last_known_x"},
            {16, l(), "last_known_y"}, {20, l(), "last_known_depth"},
            {24, l(), "horizon_y"}, {28, b(), "rapid_sub"},
            {29, b(), "sound_on"}, {30, b(), "daytime"},
            {31, b(), "suspended"}, {32, b(), "menus_enabled"},
            {33, sb(), "time_scale"}, {34, b(), "level"},
            {35, b(), "tender_visit"}, {36, bool(), "aground"},
            {37, subStatus, "sub_afloat"},
            {38, array(damageState, 14), "damaged_systems"}
        });
        Structure mission = struct("MissionHeader", 264, new Object[][] {
            {0, array(CharDataType.dataType, 256), "orders"}, {256, b(), "required"},
            {257, bool(), "accomplished"}, {258, missionCategory, "category"},
            {259, b(), "padding_103"}, {260, b(), "target_quadrant"},
            {261, b(), "hours"}, {262, b(), "ship_count"}, {263, b(), "padding_107"}
        });
        Structure shipSlot = struct("ShipSlot", 242, new Object[][] {
            {0, b(), "next_waypoint"}, {1, array(b(), 30), "opaque_001"},
            {31, sb(), "hit_points"},
            {32, b(), "waypoint_count"}, {33, b(), "loop_waypoint"},
            {34, array(l(), 21), "waypoint_x"}, {118, array(l(), 21), "waypoint_y"},
            {202, l(), "x"}, {206, l(), "y"},
            {210, array(b(), 8), "opaque_0d2"}, {218, l(), "course"},
            {222, s(), "x10"}, {224, s(), "y10"}, {226, s(), "echo_x"},
            {228, s(), "echo_y"}, {230, s(), "echo_timer"},
            {232, shipClass, "ship_class"}, {233, shipArmament, "armed"},
            // Mac CODE reads this as a long. ShipName values are not imported until its table is verified.
            {234, l(), "name_index"}, {238, l(), "speed"}
        });
        Structure sub = struct("Sub", 3416, new Object[][] {
            {0, sb(), "mines"}, {1, b(), "next_mine_slot"},
            {2, array(b(), 8), "padding_002"},
            {10, rect, "selected_tube_up_button"},
            {18, rect, "selected_tube_down_button"},
            {26, rect, "mine_delay_up_button"},
            {34, rect, "mine_delay_down_button"},
            {42, rect, "mine_ready_lamp"}, {50, rect, "selected_tube_rect"},
            {58, rect, "mine_delay_rect"}, {66, rect, "mines_left_rect"},
            {74, array(mineSlot, 11), "laid_mines"}, {222, tubePanel, "tube_panel"},
            {206, point, "mines_left_position"}, {210, point, "mine_delay_position"},
            {214, point, "selected_tube_position"}, {218, l(), "selected_tube"},
            {674, dial, "depth"}, {712, dial, "speed"}, {750, dial, "heading"},
            {788, periscope, "periscope"}, {798, throttle, "throttle"},
            {800, helm, "helm"}, {810, l(), "radar_angle"},
            {814, l(), "radar_drawn_angle"}, {818, radarPower, "radar_on"},
            {819, b(), "opaque_333"},
            {820, levelGauge, "battery"}, {852, levelGauge, "fuel"},
            {884, oxygenGauge, "oxygen"}, {900, l(), "x"}, {904, l(), "y"},
            {908, array(b(), 4), "padding_38c"},
            {912, s(), "x10"}, {914, s(), "y10"}, {916, powerPanel, "power"},
            {950, flash, "power_flash"}, {960, flash, "damage_flash"},
            {970, mission, "mission"}, {1234, array(b(), 4), "captains_log"},
            {1238, array(shipSlot, 9), "ships"}
        });
        Structure gameState = struct("GameState", 3658, new Object[][] {
            {0, shipSlot, "legacy_ship_record"}, {242, sub, "sub"}
        });

        Structure missionFile = struct("MissionFile", 2200, new Object[][] {
            {0, mission, "mission"}, {264, array(shipSlot, 8), "ships"}
        });
        Structure shipListRecord = struct("ShipListRecord", 38, new Object[][] {
            {0, l(), "tonnage"}, {4, s(), "reserved"},
            {6, array(CharDataType.dataType, 32), "name"}
        });
        Structure gameSaveFile = struct("GameSaveFile", 3996, new Object[][] {
            {0, gameState, "game_state"}, {3658, gameStatus, "game_status"},
            {3710, subCondition, "sub_condition"}, {3750, subSettings, "sub_settings"},
            {3761, shipSettings, "ship_settings"},
            {3779, array(s(), 89), "ship_name_usage"},
            {3957, missionProgress, "mission_progress"},
            {3983, array(b(), 13), "file_trailing"}
        });

        // A5 points 0x1600 bytes past this view. Only ranges independently
        // corroborated by Mac instructions are named; gaps remain undefined.
        Structure a5Globals = struct("A5GameGlobals", 0x1600, new Object[][] {
            {0x0000, array(l(), 8), "menus"},                    // A5-0x1600
            {0x0020, rect, "view_rect"},                         // A5-0x15e0
            {0x0028, rect, "panel_bounds"},
            {0x0030, rect, "view_bounds"},
            {0x0038, rect, "chart_bounds"},
            {0x0040, rect, "gauge_bounds"},
            {0x0048, rect, "periscope_bounds"},
            {0x0050, rect, "damage_bounds"},
            {0x0058, rect, "mini_chart_bounds"},
            {0x0060, rect, "gauge_text_bounds"},                 // A5-0x15a0
            {0x0068, array(rect, 5), "panel_zones"},             // A5-0x1598
            {0x0090, array(rect, 12), "chart_picture_rects"},    // A5-0x1570
            {0x00f0, array(l(), 12), "hit_region_handles"},      // A5-0x1510
            {0x0120, array(b(), 8), "black_pattern"},            // A5-0x14e0
            {0x0128, array(b(), 8), "gray_pattern"},
            {0x0130, array(b(), 8), "white_pattern"},
            {0x0138, array(b(), 8), "chart_border_pattern"},
            {0x0140, array(l(), 12), "chart_picture_ids"},       // A5-0x14c0
            {0x0170, bool(), "map_mode"},                        // A5-0x1490
            {0x0171, bool(), "periscope_mode"},                  // A5-0x148f
            {0x0172, ptr(grafPort), "gauge_text_port"},
            {0x0176, ptr(grafPort), "mini_chart_port"},
            {0x017a, ptr(grafPort), "damage_port"},
            {0x017e, ptr(grafPort), "periscope_port"},
            {0x0182, ptr(grafPort), "gauge_port"},
            {0x0186, ptr(grafPort), "chart_port"},
            {0x018a, ptr(grafPort), "view_port"},
            {0x018e, ptr(grafPort), "panel_port"},               // A5-0x1472
            {0x0192, subCondition, "sub_condition"},             // A5-0x146e
            {0x01ba, gameStatus, "game_status"},                 // A5-0x1446
            {0x01ee, missionProgress, "mission_progress"},       // A5-0x1412
            {0x0208, bitMap, "periscope_bitmap"},                // A5-0x13f8
            {0x0216, shipSettings, "ship_settings"},             // A5-0x13ea
            {0x0228, array(b(), 4480), "periscope_bitmap_data"}, // A5-0x13d8
            {0x13a8, l(), "copy_protection_failed"},             // A5-0x0258
            {0x13ac, l(), "copy_protection_clock"},              // A5-0x0254
            {0x13b0, l(), "mission_delta_ticks"},                // A5-0x0250
            {0x13b4, l(), "delta_ticks"},                        // A5-0x024c
            {0x13b8, l(), "last_tick"},
            {0x13bc, l(), "radar_delta_ticks"},
            {0x13c0, l(), "radar_tick"},
            {0x13c4, l(), "last_radar_tick"},                    // A5-0x023c
            {0x13c8, array(b(), 21), "chart_quadrant_available"},// A5-0x0238
            {0x13dd, subSettings, "sub_settings"},               // A5-0x0223
            {0x13e8, bool(), "resolve_ship_contacts_hit_reported"}, // A5-0x0218
            {0x13e9, bool(), "periscope_view_dirty"},            // A5-0x0217
            {0x13ea, array(rect, 12), "chart_proximity_rects"},  // A5-0x0216
            {0x144a, array(s(), 89), "ship_name_usage"},         // A5-0x01b6
            {0x14fc, l(), "QD"}                                  // A5-0x0104
        });

        println("Installed /GatoMac types in " + currentProgram.getName() +
            ": Sub=" + sub.getLength() + ", GameState=" + gameState.getLength() +
            ", ships@" + (242 + 1238) + ", MissionFile=" +
            missionFile.getLength() + ", GameSaveFile=" + gameSaveFile.getLength() +
            ", ShipListRecord=" + shipListRecord.getLength() +
            ", GrafPort=" + grafPort.getLength() +
            ", IOParam=" + ioParam.getLength() +
            ", CntrlParam=" + cntrlParam.getLength() +
            ", A5GameGlobals=" + a5Globals.getLength() +
            ", PanelClickZone=" + panelClickZone.getLength() +
            ", MenuCommandId=" + menuCommandId.getLength());
    }
}
