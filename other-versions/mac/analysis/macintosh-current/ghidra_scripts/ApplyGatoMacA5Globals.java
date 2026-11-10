// Names verified A5-relative displacements without inventing an absolute A5 address.
//@category Gato

import java.util.LinkedHashMap;
import java.util.Map;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.lang.Register;
import ghidra.program.model.symbol.Equate;
import ghidra.program.model.symbol.EquateTable;

public class ApplyGatoMacA5Globals extends GhidraScript {
    private final Map<Long, String> names = new LinkedHashMap<>();

    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    private void add(long displacement, String name) {
        names.put(displacement, name);
    }

    private void addRectInterior(long displacement, String name) {
        add(displacement + 2, name + "_left");
        add(displacement + 4, name + "_bottom");
        add(displacement + 6, name + "_right");
    }

    private void addLongLowWord(long displacement, String name) {
        add(displacement + 2, name + "_low_word");
    }

    private void populate() {
        add(-0x1600, "menus");
        add(-0x15e0, "view_rect");
        add(-0x15d8, "panel_bounds");
        add(-0x15d0, "view_bounds");
        add(-0x15c8, "chart_bounds");
        add(-0x15c0, "gauge_bounds");
        add(-0x15b8, "periscope_bounds");
        add(-0x15b0, "damage_bounds");
        add(-0x15a8, "mini_chart_bounds");
        add(-0x15a0, "gauge_text_bounds");
        add(-0x1598, "panel_zones");
        add(-0x1570, "chart_picture_rects");
        add(-0x1510, "hit_region_handles");
        add(-0x14e0, "black_pattern");
        add(-0x14d8, "gray_pattern");
        add(-0x14d0, "white_pattern");
        add(-0x14c8, "chart_border_pattern");
        add(-0x14c0, "chart_picture_ids");
        add(-0x1490, "map_mode");
        add(-0x148f, "periscope_mode");
        add(-0x148e, "gauge_text_port");
        add(-0x148a, "mini_chart_port");
        add(-0x1486, "damage_port");
        add(-0x1482, "periscope_port");
        add(-0x147e, "gauge_port");
        add(-0x147a, "chart_port");
        add(-0x1476, "view_port");
        add(-0x1472, "panel_port");
        add(-0x146e, "sub_condition_hull_damage");
        add(-0x146a, "sub_condition_pressure_strain");
        add(-0x1466, "sub_condition_mine_slots_used");
        add(-0x1446, "game_status_alarm_cooldown");
        add(-0x1442, "game_status_detection");
        add(-0x143e, "game_status_attack_cooldown");
        add(-0x143a, "game_status_last_known_x");
        add(-0x1436, "game_status_last_known_y");
        add(-0x1432, "game_status_last_known_depth");
        add(-0x142e, "game_status_horizon_y");
        add(-0x142a, "game_status_rapid_sub");
        add(-0x1429, "game_status_sound_on");
        add(-0x1428, "game_status_daytime");
        add(-0x1427, "game_status_suspended");
        add(-0x1426, "game_status_menus_enabled");
        add(-0x1425, "game_status_time_scale");
        add(-0x1424, "game_status_level");
        add(-0x1423, "game_status_tender_visit");
        add(-0x1422, "game_status_aground");
        add(-0x1421, "game_status_sub_afloat");
        add(-0x1420, "game_status_damaged_systems");
        add(-0x1412, "mission_progress_mission_clock");
        add(-0x140e, "mission_progress_destroy_done");
        add(-0x140a, "mission_progress_rescue_done");
        add(-0x1406, "mission_progress_mine_done");
        add(-0x1402, "mission_progress_mission_count");
        add(-0x13fe, "mission_progress_tender_alert");
        add(-0x13fa, "mission_progress_task_done");
        add(-0x13f8, "periscope_bitmap");
        add(-0x13ea, "ship_settings");
        add(-0x13e9, "ship_settings_cruise_speed");
        add(-0x13e8, "ship_settings_battle_speed");
        add(-0x13e3, "ship_settings_aggressive");
        add(-0x13de, "ship_settings_hull_hardness");
        add(-0x13d8, "periscope_bitmap_data");
        add(-0x0258, "copy_protection_failed");
        add(-0x0254, "copy_protection_clock");
        add(-0x0250, "mission_delta_ticks");
        add(-0x024c, "delta_ticks");
        add(-0x0248, "last_tick");
        add(-0x0244, "radar_delta_ticks");
        add(-0x0240, "radar_tick");
        add(-0x023c, "last_radar_tick");
        add(-0x0238, "chart_quadrant_available");
        add(-0x0223, "sub_settings_acceleration");
        add(-0x0222, "sub_settings_turn_rate");
        add(-0x0221, "sub_settings_dive_rate");
        add(-0x0220, "sub_settings_battery");
        add(-0x021f, "sub_settings_fuel");
        add(-0x021e, "sub_settings_oxygen");
        add(-0x021d, "sub_settings_torpedo_speed");
        add(-0x021c, "sub_settings_diesel_depth");
        add(-0x021a, "sub_settings_hull_strength");
        add(-0x0218, "resolve_ship_contacts_hit_reported");
        add(-0x0217, "periscope_view_dirty");
        add(-0x0216, "chart_proximity_rects");
        add(-0x01b6, "ship_name_usage");

        for (int i = 1; i < 8; i++) add(-0x1600 + i * 4, "menus_" + i);
        long[] rects = { -0x15e0, -0x15d8, -0x15d0, -0x15c8, -0x15c0,
                         -0x15b8, -0x15b0, -0x15a8, -0x15a0 };
        String[] rectNames = { "view_rect", "panel_bounds", "view_bounds", "chart_bounds",
                               "gauge_bounds", "periscope_bounds", "damage_bounds",
                               "mini_chart_bounds", "gauge_text_bounds" };
        for (int i = 0; i < rects.length; i++) addRectInterior(rects[i], rectNames[i]);
        for (int i = 0; i < 5; i++) {
            long base = -0x1598 + i * 8;
            if (i != 0) add(base, "panel_zones_" + i);
            addRectInterior(base, "panel_zones_" + i);
        }
        for (int i = 0; i < 12; i++) {
            long base = -0x1570 + i * 8;
            if (i != 0) add(base, "chart_picture_rects_" + i);
            addRectInterior(base, "chart_picture_rects_" + i);
            if (i != 0) add(-0x1510 + i * 4, "hit_region_handles_" + i);
            if (i != 0) add(-0x14c0 + i * 4, "chart_picture_ids_" + i);
            long proximity = -0x0216 + i * 8;
            if (i != 0) add(proximity, "chart_proximity_rects_" + i);
            addRectInterior(proximity, "chart_proximity_rects_" + i);
        }
        long[] conditionLongs = { -0x146e, -0x146a, -0x1466 };
        String[] conditionNames = { "sub_condition_hull_damage", "sub_condition_pressure_strain",
                                    "sub_condition_mine_slots_used" };
        for (int i = 0; i < conditionLongs.length; i++)
            addLongLowWord(conditionLongs[i], conditionNames[i]);
        long[] statusLongs = { -0x1446, -0x1442, -0x143e, -0x143a,
                               -0x1436, -0x1432, -0x142e };
        String[] statusNames = { "game_status_alarm_cooldown", "game_status_detection",
            "game_status_attack_cooldown", "game_status_last_known_x",
            "game_status_last_known_y", "game_status_last_known_depth",
            "game_status_horizon_y" };
        for (int i = 0; i < statusLongs.length; i++)
            addLongLowWord(statusLongs[i], statusNames[i]);
        for (int i = 1; i < 14; i++) add(-0x1420 + i, "game_status_damaged_systems_" + i);
        long[] progressLongs = { -0x1412, -0x140e, -0x140a, -0x1406, -0x1402, -0x13fe };
        String[] progressNames = { "mission_progress_mission_clock", "mission_progress_destroy_done",
            "mission_progress_rescue_done", "mission_progress_mine_done",
            "mission_progress_mission_count", "mission_progress_tender_alert" };
        for (int i = 0; i < progressLongs.length; i++)
            addLongLowWord(progressLongs[i], progressNames[i]);
        add(-0x13f4, "periscope_bitmap_row_bytes");
        add(-0x13f2, "periscope_bitmap_bounds");
        addRectInterior(-0x13f2, "periscope_bitmap_bounds");
        for (int i = 1; i < 5; i++) {
            add(-0x13e8 + i, "ship_settings_battle_speed_" + i);
            add(-0x13e3 + i, "ship_settings_aggressive_" + i);
            add(-0x13de + i, "ship_settings_hull_hardness_" + i);
        }
        for (long base : new long[] { -0x0250, -0x024c, -0x0248, -0x0244, -0x0240, -0x023c })
            addLongLowWord(base, names.get(base));
        add(-0x0242, "radar_delta_ticks_low_word");
    }

    private boolean hasA5(Object[] objects) {
        for (Object object : objects) {
            if (object instanceof Register &&
                    ((Register)object).getName().equalsIgnoreCase("A5")) return true;
        }
        return false;
    }

    @Override
    public void run() throws Exception {
        populate();
        EquateTable table = currentProgram.getEquateTable();
        int references = 0;
        int instructions = 0;
        Instruction instruction = currentProgram.getListing().getInstructionAt(
            currentProgram.getMinAddress());
        if (instruction == null) {
            instruction = currentProgram.getListing().getInstructionAfter(
                currentProgram.getMinAddress());
        }
        while (instruction != null && !monitor.isCancelled()) {
            boolean changed = false;
            for (int operand = 0; operand < instruction.getNumOperands(); operand++) {
                Object[] objects = instruction.getOpObjects(operand);
                if (!hasA5(objects)) continue;
                for (Object object : objects) {
                    if (!(object instanceof Scalar)) continue;
                    Scalar scalar = (Scalar)object;
                    String field = names.get(scalar.getSignedValue());
                    if (field == null) continue;
                    String equateName = "a5_" + field;
                    Equate equate = table.getEquate(equateName);
                    if (equate == null) {
                        equate = table.createEquate(equateName, scalar.getValue());
                    }
                    equate.addReference(instruction.getAddress(), operand);
                    references++;
                    changed = true;
                    String marker = "A5 global: " + field;
                    String comment = instruction.getComment(CodeUnit.EOL_COMMENT);
                    if (comment == null) instruction.setComment(CodeUnit.EOL_COMMENT, marker);
                    else if (!comment.contains(marker))
                        instruction.setComment(CodeUnit.EOL_COMMENT, comment + " | " + marker);
                }
            }
            if (changed) instructions++;
            instruction = currentProgram.getListing().getInstructionAfter(
                instruction.getAddress());
        }
        println("A5BIND\t" + currentProgram.getName() + "\t" + instructions +
                "\t" + references);
    }
}
