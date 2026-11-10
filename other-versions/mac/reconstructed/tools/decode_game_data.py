#!/usr/bin/env python3
"""Decode and losslessly rebuild the Macintosh mission and save data files."""

from pathlib import Path
import argparse
import csv
import json
import struct


ROOT = Path(__file__).resolve().parents[1]
EXTRACTED = ROOT.parent / "extracted"
DATA = ROOT / "data"
MISSIONS = DATA / "missions"
SAVES = DATA / "saves"

MISSION_COUNT = 30
MISSION_SIZE = 2200
MISSION_HEADER_SIZE = 264
SHIP_SIZE = 242
SAVE_CORE_SIZE = 3983
SAVE_FILE_SIZE = 3996

MISSION_CATEGORIES = {1: "DESTROY", 2: "RESCUE", 3: "MINE"}
SHIP_CLASSES = {
    0: "PT_BOAT", 1: "DESTROYER", 2: "FREIGHTER",
    3: "TROOP_CARRIER", 4: "TANKER", 5: "SUB_TENDER",
}


class Reader:
    def __init__(self, data):
        self.data = data
        self.offset = 0

    def take(self, size):
        value = self.data[self.offset:self.offset + size]
        if len(value) != size:
            raise ValueError("truncated data at offset 0x%x" % self.offset)
        self.offset += size
        return value

    def raw(self, size):
        return self.take(size).hex()

    def u8(self):
        return self.take(1)[0]

    def i8(self):
        return struct.unpack(">b", self.take(1))[0]

    def i16(self):
        return struct.unpack(">h", self.take(2))[0]

    def i32(self):
        return struct.unpack(">l", self.take(4))[0]


class Writer:
    def __init__(self):
        self.data = bytearray()

    def raw(self, value):
        self.data.extend(bytes.fromhex(value))

    def u8(self, value):
        self.data.extend(struct.pack(">B", value))

    def i8(self, value):
        self.data.extend(struct.pack(">b", value))

    def i16(self, value):
        self.data.extend(struct.pack(">h", value))

    def i32(self, value):
        self.data.extend(struct.pack(">l", value))


def fixed_c_string(raw):
    end = raw.find(b"\0")
    text = raw if end < 0 else raw[:end]
    return text.decode("mac_roman")


def read_rect(reader):
    return {"top": reader.i16(), "left": reader.i16(),
            "bottom": reader.i16(), "right": reader.i16()}


def write_rect(writer, value):
    for key in ("top", "left", "bottom", "right"):
        writer.i16(value[key])


def read_point(reader):
    return {"v": reader.i16(), "h": reader.i16()}


def write_point(writer, value):
    writer.i16(value["v"])
    writer.i16(value["h"])


def read_mission_header(reader):
    orders_raw = reader.take(256)
    return {
        "orders": fixed_c_string(orders_raw),
        "orders_raw_hex": orders_raw.hex(),
        "required": reader.u8(),
        "accomplished": reader.u8(),
        "category": reader.u8(),
        "category_name": None,
        "padding_103": reader.u8(),
        "target_quadrant": reader.u8(),
        "hours": reader.u8(),
        "ship_count": reader.u8(),
        "padding_107": reader.u8(),
    }


def finish_mission_header(value):
    value["category_name"] = MISSION_CATEGORIES.get(
        value["category"], "UNKNOWN_%d" % value["category"])
    return value


def write_mission_header(writer, value):
    raw = bytes.fromhex(value["orders_raw_hex"])
    if len(raw) != 256 or fixed_c_string(raw) != value["orders"]:
        raise ValueError("orders text does not match its fixed field")
    writer.data.extend(raw)
    for key in ("required", "accomplished", "category", "padding_103",
                "target_quadrant", "hours", "ship_count", "padding_107"):
        writer.u8(value[key])


def read_ship(reader):
    value = {
        "next_waypoint": reader.u8(),
        "opaque_001_hex": reader.raw(30),
        "hit_points": reader.i8(),
        "waypoint_count": reader.u8(),
        "loop_waypoint": reader.u8(),
        "waypoint_x": [reader.i32() for _ in range(21)],
        "waypoint_y": [reader.i32() for _ in range(21)],
        "x": reader.i32(),
        "y": reader.i32(),
        "opaque_0d2_hex": reader.raw(8),
        "course": reader.i32(),
        "x10": reader.i16(),
        "y10": reader.i16(),
        "echo_x": reader.i16(),
        "echo_y": reader.i16(),
        "echo_timer": reader.i16(),
        "ship_class": reader.u8(),
        "armed": reader.u8(),
        "name_index": reader.i32(),
        "speed": reader.i32(),
    }
    value["ship_class_name"] = SHIP_CLASSES.get(
        value["ship_class"], "UNKNOWN_%d" % value["ship_class"])
    return value


def write_ship(writer, value):
    writer.u8(value["next_waypoint"])
    writer.raw(value["opaque_001_hex"])
    writer.i8(value["hit_points"])
    writer.u8(value["waypoint_count"])
    writer.u8(value["loop_waypoint"])
    for item in value["waypoint_x"]:
        writer.i32(item)
    for item in value["waypoint_y"]:
        writer.i32(item)
    writer.i32(value["x"])
    writer.i32(value["y"])
    writer.raw(value["opaque_0d2_hex"])
    writer.i32(value["course"])
    for key in ("x10", "y10", "echo_x", "echo_y", "echo_timer"):
        writer.i16(value[key])
    writer.u8(value["ship_class"])
    writer.u8(value["armed"])
    writer.i32(value["name_index"])
    writer.i32(value["speed"])


def read_mission(data, number):
    reader = Reader(data)
    value = {
        "mission_number": number,
        "header": finish_mission_header(read_mission_header(reader)),
        "ships": [read_ship(reader) for _ in range(8)],
    }
    if reader.offset != MISSION_SIZE:
        raise AssertionError("mission parser ended at %d" % reader.offset)
    return value


def write_mission(value):
    writer = Writer()
    write_mission_header(writer, value["header"])
    for ship in value["ships"]:
        write_ship(writer, ship)
    if len(writer.data) != MISSION_SIZE:
        raise AssertionError("mission encoder produced %d bytes" % len(writer.data))
    return bytes(writer.data)


def read_mine(reader):
    return {"timer": reader.i32(), "x10": reader.i32(), "y10": reader.i32()}


def write_mine(writer, value):
    writer.i32(value["timer"])
    writer.i32(value["x10"])
    writer.i32(value["y10"])


def read_tube(reader):
    return {
        "active": reader.u8(), "load": reader.u8(),
        "x10": reader.i16(), "y10": reader.i16(),
        "mine_delay": reader.i32(), "heading": reader.i32(),
        "run_time": reader.i32(), "x": reader.i32(), "y": reader.i32(),
        "rect": read_rect(reader), "text_y": reader.i16(),
        "text_x": reader.i16(),
    }


def write_tube(writer, value):
    writer.u8(value["active"]); writer.u8(value["load"])
    writer.i16(value["x10"]); writer.i16(value["y10"])
    for key in ("mine_delay", "heading", "run_time", "x", "y"):
        writer.i32(value[key])
    write_rect(writer, value["rect"])
    writer.i16(value["text_y"]); writer.i16(value["text_x"])


def read_tube_panel(reader):
    return {
        "stern_open": reader.u8(), "bow_open": reader.u8(),
        "torpedoes": reader.i32(),
        "tubes": [read_tube(reader) for _ in range(11)],
        "torpedo_text_y": reader.i16(), "torpedo_text_x": reader.i16(),
        "stern_door_lamp": read_rect(reader),
        "bow_door_lamp": read_rect(reader),
        "torpedo_count_rect": read_rect(reader),
    }


def write_tube_panel(writer, value):
    writer.u8(value["stern_open"]); writer.u8(value["bow_open"])
    writer.i32(value["torpedoes"])
    for tube in value["tubes"]:
        write_tube(writer, tube)
    writer.i16(value["torpedo_text_y"]); writer.i16(value["torpedo_text_x"])
    write_rect(writer, value["stern_door_lamp"])
    write_rect(writer, value["bow_door_lamp"])
    write_rect(writer, value["torpedo_count_rect"])


def read_dial(reader):
    return {
        "needle_value": reader.i32(), "shown_value": reader.i32(),
        "max": reader.i32(), "needle_length": reader.i32(),
        "value": reader.i32(), "y": reader.i16(), "x": reader.i16(),
        "text_y": reader.i16(), "text_x": reader.i16(),
        "text_rect": read_rect(reader), "opaque_024_hex": reader.raw(2),
    }


def write_dial(writer, value):
    for key in ("needle_value", "shown_value", "max", "needle_length", "value"):
        writer.i32(value[key])
    for key in ("y", "x", "text_y", "text_x"):
        writer.i16(value[key])
    write_rect(writer, value["text_rect"]); writer.raw(value["opaque_024_hex"])


def read_level(reader):
    return {
        "value": reader.i32(), "shown_value": reader.i32(),
        "low_level": reader.i32(), "bar_rect": read_rect(reader),
        "lamp_rect": read_rect(reader), "text_y": reader.i16(),
        "text_x": reader.i16(),
    }


def write_level(writer, value):
    writer.i32(value["value"]); writer.i32(value["shown_value"])
    writer.i32(value["low_level"]); write_rect(writer, value["bar_rect"])
    write_rect(writer, value["lamp_rect"])
    writer.i16(value["text_y"]); writer.i16(value["text_x"])


def read_flash(reader):
    return {"kind": reader.u8(), "count": reader.u8(), "rect": read_rect(reader)}


def write_flash(writer, value):
    writer.u8(value["kind"]); writer.u8(value["count"])
    write_rect(writer, value["rect"])


def read_sub(reader):
    value = {
        "mines": reader.i8(), "next_mine_slot": reader.u8(),
        "padding_002_hex": reader.raw(8),
    }
    for name in ("selected_tube_up_button", "selected_tube_down_button",
                 "mine_delay_up_button", "mine_delay_down_button",
                 "mine_ready_lamp", "selected_tube_rect", "mine_delay_rect",
                 "mines_left_rect"):
        value[name] = read_rect(reader)
    value.update({
        "laid_mines": [read_mine(reader) for _ in range(11)],
        "mines_left_position": read_point(reader),
        "mine_delay_position": read_point(reader),
        "selected_tube_position": read_point(reader),
        "selected_tube": reader.i32(),
        "tube_panel": read_tube_panel(reader),
        "depth": read_dial(reader), "speed": read_dial(reader),
        "heading": read_dial(reader),
        "periscope": {"button": read_rect(reader), "up": reader.u8(),
                       "direction": reader.u8()},
        "throttle": {"setting": reader.i8(), "shown": reader.i8()},
        "helm": {"dive_planes": reader.i8(), "rudder": reader.i8(),
                 "centered_lamp": read_rect(reader)},
        "radar_angle": reader.i32(), "radar_drawn_angle": reader.i32(),
        "radar_on": reader.u8(), "opaque_333": reader.u8(),
        "battery": read_level(reader), "fuel": read_level(reader),
        "oxygen": {"value": reader.i32(), "shown_value": reader.i32(),
                   "lamp_rect": read_rect(reader)},
        "x": reader.i32(), "y": reader.i32(),
        "padding_38c_hex": reader.raw(4),
        "x10": reader.i16(), "y10": reader.i16(),
    })
    value["power"] = {
        "buttons": [read_rect(reader) for _ in range(3)],
        "opaque_018_hex": reader.raw(8),
        "mode": reader.u8(), "opaque_021": reader.u8(),
    }
    value.update({
        "power_flash": read_flash(reader),
        "damage_flash": read_flash(reader),
        "mission": finish_mission_header(read_mission_header(reader)),
        "captains_log_hex": reader.raw(4),
        "ships": [read_ship(reader) for _ in range(9)],
    })
    return value


def write_sub(writer, value):
    writer.i8(value["mines"]); writer.u8(value["next_mine_slot"])
    writer.raw(value["padding_002_hex"])
    for name in ("selected_tube_up_button", "selected_tube_down_button",
                 "mine_delay_up_button", "mine_delay_down_button",
                 "mine_ready_lamp", "selected_tube_rect", "mine_delay_rect",
                 "mines_left_rect"):
        write_rect(writer, value[name])
    for mine in value["laid_mines"]: write_mine(writer, mine)
    write_point(writer, value["mines_left_position"])
    write_point(writer, value["mine_delay_position"])
    write_point(writer, value["selected_tube_position"])
    writer.i32(value["selected_tube"]); write_tube_panel(writer, value["tube_panel"])
    write_dial(writer, value["depth"]); write_dial(writer, value["speed"])
    write_dial(writer, value["heading"])
    write_rect(writer, value["periscope"]["button"])
    writer.u8(value["periscope"]["up"]); writer.u8(value["periscope"]["direction"])
    writer.i8(value["throttle"]["setting"]); writer.i8(value["throttle"]["shown"])
    writer.i8(value["helm"]["dive_planes"]); writer.i8(value["helm"]["rudder"])
    write_rect(writer, value["helm"]["centered_lamp"])
    writer.i32(value["radar_angle"]); writer.i32(value["radar_drawn_angle"])
    writer.u8(value["radar_on"]); writer.u8(value["opaque_333"])
    write_level(writer, value["battery"]); write_level(writer, value["fuel"])
    writer.i32(value["oxygen"]["value"]); writer.i32(value["oxygen"]["shown_value"])
    write_rect(writer, value["oxygen"]["lamp_rect"])
    writer.i32(value["x"]); writer.i32(value["y"])
    writer.raw(value["padding_38c_hex"])
    writer.i16(value["x10"]); writer.i16(value["y10"])
    for rect in value["power"]["buttons"]: write_rect(writer, rect)
    writer.raw(value["power"]["opaque_018_hex"])
    writer.u8(value["power"]["mode"]); writer.u8(value["power"]["opaque_021"])
    write_flash(writer, value["power_flash"]); write_flash(writer, value["damage_flash"])
    write_mission_header(writer, value["mission"])
    writer.raw(value["captains_log_hex"])
    for ship in value["ships"]: write_ship(writer, ship)


def read_save(data, slot):
    if len(data) != SAVE_FILE_SIZE:
        raise ValueError("Game%d must be %d bytes" % (slot, SAVE_FILE_SIZE))
    reader = Reader(data)
    value = {"slot": slot, "game_state": {"legacy_ship_record": read_ship(reader)}}
    value["game_state"]["sub"] = read_sub(reader)
    value["game_status"] = {
        "alarm_cooldown": reader.i32(), "detection": reader.i32(),
        "attack_cooldown": reader.i32(), "last_known_x": reader.i32(),
        "last_known_y": reader.i32(), "last_known_depth": reader.i32(),
        "horizon_y": reader.i32(), "rapid_sub": reader.u8(),
        "sound_on": reader.u8(), "daytime": reader.u8(),
        "suspended": reader.u8(), "menus_enabled": reader.u8(),
        "time_scale": reader.i8(), "level": reader.u8(),
        "tender_visit": reader.u8(), "aground": reader.u8(),
        "sub_afloat": reader.u8(),
        "damaged_systems": [reader.u8() for _ in range(14)],
    }
    value["sub_condition"] = {
        "hull_damage": reader.i32(), "pressure_strain": reader.i32(),
        "mine_slots_used": reader.i32(),
        "unused": [reader.i32() for _ in range(7)],
    }
    value["sub_settings"] = {
        key: reader.i8() for key in
        ("acceleration", "turn_rate", "dive_rate", "battery", "fuel",
         "oxygen", "torpedo_speed", "diesel_depth", "unused_008",
         "hull_strength", "unused_00a")
    }
    value["ship_settings"] = {
        "turn_rate": reader.i8(), "cruise_speed": reader.i8(),
        "battle_speed": [reader.u8() for _ in range(5)],
        "aggressive": [reader.u8() for _ in range(5)],
        "hull_hardness": [reader.u8() for _ in range(5)],
        "padding_011": reader.u8(),
    }
    value["ship_name_usage"] = [reader.i16() for _ in range(89)]
    value["mission_progress"] = {
        "mission_clock": reader.i32(), "destroy_done": reader.i32(),
        "rescue_done": reader.i32(), "mine_done": reader.i32(),
        "mission_count": reader.i32(), "tender_alert": reader.i32(),
        "task_done": reader.u8(), "padding_019": reader.u8(),
    }
    if reader.offset != SAVE_CORE_SIZE:
        raise AssertionError("save core parser ended at %d" % reader.offset)
    value["file_trailing_hex"] = reader.raw(SAVE_FILE_SIZE - SAVE_CORE_SIZE)
    return value


def write_save(value):
    writer = Writer()
    write_ship(writer, value["game_state"]["legacy_ship_record"])
    write_sub(writer, value["game_state"]["sub"])
    status = value["game_status"]
    for key in ("alarm_cooldown", "detection", "attack_cooldown",
                "last_known_x", "last_known_y", "last_known_depth", "horizon_y"):
        writer.i32(status[key])
    for key in ("rapid_sub", "sound_on", "daytime", "suspended",
                "menus_enabled"):
        writer.u8(status[key])
    writer.i8(status["time_scale"])
    for key in ("level", "tender_visit", "aground", "sub_afloat"):
        writer.u8(status[key])
    for item in status["damaged_systems"]: writer.u8(item)
    condition = value["sub_condition"]
    for key in ("hull_damage", "pressure_strain", "mine_slots_used"):
        writer.i32(condition[key])
    for item in condition["unused"]: writer.i32(item)
    settings = value["sub_settings"]
    for key in ("acceleration", "turn_rate", "dive_rate", "battery", "fuel",
                "oxygen", "torpedo_speed", "diesel_depth", "unused_008",
                "hull_strength", "unused_00a"):
        writer.i8(settings[key])
    ships = value["ship_settings"]
    writer.i8(ships["turn_rate"]); writer.i8(ships["cruise_speed"])
    for key in ("battle_speed", "aggressive", "hull_hardness"):
        for item in ships[key]: writer.u8(item)
    writer.u8(ships["padding_011"])
    for item in value["ship_name_usage"]: writer.i16(item)
    progress = value["mission_progress"]
    for key in ("mission_clock", "destroy_done", "rescue_done", "mine_done",
                "mission_count", "tender_alert"):
        writer.i32(progress[key])
    writer.u8(progress["task_done"]); writer.u8(progress["padding_019"])
    if len(writer.data) != SAVE_CORE_SIZE:
        raise AssertionError("save encoder produced %d core bytes" % len(writer.data))
    writer.raw(value["file_trailing_hex"])
    return bytes(writer.data)


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2, ensure_ascii=False) + "\n",
                    encoding="utf-8")


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def decode_all():
    mission_data = (EXTRACTED / "Mission File.data").read_bytes()
    if len(mission_data) != MISSION_COUNT * MISSION_SIZE:
        raise ValueError("Mission File has unexpected size")
    mission_rows = []
    for index in range(MISSION_COUNT):
        number = index + 1
        value = read_mission(
            mission_data[index * MISSION_SIZE:(index + 1) * MISSION_SIZE], number)
        write_json(MISSIONS / ("mission-%02d.json" % number), value)
        header = value["header"]
        mission_rows.append({
            "mission": number, "category": header["category_name"],
            "required": header["required"], "accomplished": header["accomplished"],
            "target_quadrant": header["target_quadrant"], "hours": header["hours"],
            "ship_count": header["ship_count"],
            "orders": header["orders"].replace("\r", " ").replace("\n", " "),
        })
    with (DATA / "mission-summary.tsv").open("w", encoding="utf-8", newline="") as output:
        writer = csv.DictWriter(output, fieldnames=mission_rows[0].keys(),
                                delimiter="\t", lineterminator="\n")
        writer.writeheader(); writer.writerows(mission_rows)

    save_rows = []
    for slot in range(6):
        value = read_save((EXTRACTED / ("Game%d.data" % slot)).read_bytes(), slot)
        write_json(SAVES / ("game-%d.json" % slot), value)
        sub = value["game_state"]["sub"]
        header = sub["mission"]
        save_rows.append({
            "slot": slot, "mission_category": header["category_name"],
            "mission_accomplished": header["accomplished"],
            "mission_ship_count": header["ship_count"],
            "sub_x": sub["x"], "sub_y": sub["y"],
            "depth": sub["depth"]["value"],
            "torpedoes": sub["tube_panel"]["torpedoes"],
            "mines": sub["mines"], "level": value["game_status"]["level"],
            "trailing_hex": value["file_trailing_hex"],
        })
    with (DATA / "save-summary.tsv").open("w", encoding="utf-8", newline="") as output:
        writer = csv.DictWriter(output, fieldnames=save_rows[0].keys(),
                                delimiter="\t", lineterminator="\n")
        writer.writeheader(); writer.writerows(save_rows)
    print("decoded 30 missions and 6 save templates")


def verify_all():
    original_missions = (EXTRACTED / "Mission File.data").read_bytes()
    rebuilt = bytearray()
    for number in range(1, MISSION_COUNT + 1):
        value = read_json(MISSIONS / ("mission-%02d.json" % number))
        if value["mission_number"] != number:
            raise AssertionError("mission number mismatch")
        rebuilt.extend(write_mission(value))
    if bytes(rebuilt) != original_missions:
        raise AssertionError("decoded missions do not rebuild the original")

    for slot in range(6):
        rebuilt_save = write_save(read_json(SAVES / ("game-%d.json" % slot)))
        original_save = (EXTRACTED / ("Game%d.data" % slot)).read_bytes()
        if rebuilt_save != original_save:
            raise AssertionError("decoded Game%d does not rebuild the original" % slot)
    print("game data matches 30 mission records and 6 complete save files")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--decode", action="store_true")
    parser.add_argument("--verify", action="store_true")
    args = parser.parse_args()
    if not args.decode and not args.verify:
        parser.error("select --decode or --verify")
    if args.decode: decode_all()
    if args.verify: verify_all()


if __name__ == "__main__":
    main()
