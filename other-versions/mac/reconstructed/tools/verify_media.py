#!/usr/bin/env python3
"""Verify recovered Macintosh graphics and sound data against the original."""

import importlib.util
import json
import re
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
MAC_ROOT = ROOT.parent
GATO_ROOT = MAC_ROOT.parents[1]
ARTWORK_TOOL = GATO_ROOT / "tools" / "mac_artwork.py"


def load_artwork_tool():
    spec = importlib.util.spec_from_file_location("gato_mac_artwork", ARTWORK_TOOL)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def compare_graphics(art):
    extracted = MAC_ROOT / "extracted"
    original = art.resources(extracted / "Finder.rsrc")
    rebuilt = art.resources(ROOT / "rsrc" / "build" / "Gato.rsrc")
    system = art.resources(extracted / "System.rsrc")
    fonts = {
        (rid // 128, rid % 128): art.Font(data)
        for (kind, rid), (_, data) in system.items()
        if kind == "FONT" and rid % 128 and len(data) > 26
    }
    picture_count = 0
    icon_count = 0
    for key, (name, source_data) in sorted(original.items()):
        kind, rid = key
        if kind == "PICT":
            if key not in rebuilt:
                raise AssertionError("rebuilt resource is missing PICT %d" % rid)
            source_canvas = art.render(source_data, fonts)
            rebuilt_canvas = art.render(rebuilt[key][1], fonts)
            if (source_canvas.w, source_canvas.h, source_canvas.px) != (
                rebuilt_canvas.w,
                rebuilt_canvas.h,
                rebuilt_canvas.px,
            ):
                raise AssertionError("rendered PICT %d differs" % rid)
            filename = "PICT_%d%s.png" % (
                rid,
                "_" + art.safe(name) if name else "",
            )
            generated = ROOT / "tests" / "build" / "media" / filename
            generated.parent.mkdir(parents=True, exist_ok=True)
            art.write_png(generated, source_canvas.w, source_canvas.h, source_canvas.px)
            if generated.read_bytes() != (MAC_ROOT / "artwork" / filename).read_bytes():
                raise AssertionError("checked-in artwork differs for %s" % filename)
            picture_count += 1
        elif kind == "ICON":
            if key not in rebuilt or rebuilt[key][1] != source_data:
                raise AssertionError("ICON %d differs" % rid)
            pixels = bytearray(
                (source_data[y * 4 + x // 8] >> (7 - x % 8)) & 1
                for y in range(32)
                for x in range(32)
            )
            filename = "ICON_%d.png" % rid
            generated = ROOT / "tests" / "build" / "media" / filename
            generated.parent.mkdir(parents=True, exist_ok=True)
            art.write_png(generated, 32, 32, pixels)
            if generated.read_bytes() != (MAC_ROOT / "artwork" / filename).read_bytes():
                raise AssertionError("checked-in artwork differs for %s" % filename)
            icon_count += 1

    screen = (extracted / "StartupScreen.data").read_bytes()
    pixels = bytearray(
        (screen[y * 64 + x // 8] >> (7 - x % 8)) & 1
        for y in range(342)
        for x in range(512)
    )
    generated = ROOT / "tests" / "build" / "media" / "StartupScreen.png"
    art.write_png(generated, 512, 342, pixels)
    if generated.read_bytes() != (MAC_ROOT / "artwork" / "StartupScreen.png").read_bytes():
        raise AssertionError("checked-in StartupScreen.png differs")
    return {"pictures": picture_count, "icons": icon_count, "startup_screen": True}


def source_sound_arrays():
    pattern = re.compile(
        r"(?:static\s+)?SoundRecord(\d+)\s+"
        r"(snd_[A-Za-z0-9_]+)\s*=\s*\{(.*?)\};",
        re.DOTALL,
    )
    arrays = []
    for path in sorted((ROOT / "src").rglob("*.c")):
        text = path.read_text()
        for match in pattern.finditer(text):
            declared, name, body = match.groups()
            values = bytes(int(token, 0) for token in re.findall(r"0x[0-9a-fA-F]+|\d+", body))
            if len(values) != int(declared):
                raise AssertionError("%s declares %s bytes but has %d" % (name, declared, len(values)))
            if struct.unpack(">H", values[:2])[0] != len(values) - 2:
                raise AssertionError("%s has an invalid sound-record length" % name)
            arrays.append((name, path.relative_to(ROOT).as_posix(), values))
    return arrays


def compare_sounds():
    segments = {
        path.stem: path.read_bytes()
        for path in sorted((MAC_ROOT / "analysis" / "segments").glob("CODE*.bin"))
    }
    records = []
    for name, source, data in source_sound_arrays():
        matches = []
        for segment, contents in segments.items():
            start = 0
            while True:
                offset = contents.find(data, start)
                if offset < 0:
                    break
                matches.append({"segment": segment, "offset": "0x%x" % offset})
                start = offset + 1
        if not matches:
            raise AssertionError("%s was not found in the original CODE segments" % name)
        record = {
            "name": name,
            "source": source,
            "bytes": len(data),
            "matches": matches,
            "kind": "sampled" if len(data) >= 264 and data[2:6] == b"\0\0\0\0" else "command",
        }
        if record["kind"] == "sampled":
            record["rate_word"] = struct.unpack(">H", data[6:8])[0]
            record["sample_bytes"] = len(data) - 8
        records.append(record)
    return records


def main():
    graphics = compare_graphics(load_artwork_tool())
    sounds = compare_sounds()
    report = {"graphics": graphics, "sounds": sounds}
    output = ROOT / "data" / "media-validation.json"
    output.write_text(json.dumps(report, indent=2) + "\n")
    print(
        "verified %d PICTs, %d ICONs, the startup screen, and %d embedded sounds"
        % (graphics["pictures"], graphics["icons"], len(sounds))
    )


if __name__ == "__main__":
    main()
