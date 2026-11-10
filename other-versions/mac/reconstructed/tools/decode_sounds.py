#!/usr/bin/env python3
"""Decode Gato's original Sound Driver buffers and create playable previews."""

import aifc
import json
import math
from pathlib import Path
import re
import struct
import wave

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "data" / "sounds"
HORIZONTAL_RATE = 1000000.0 / 44.93
SQUARE_COUNT_CLOCK = 391680.0


def source_records():
    pattern = re.compile(
        r"(?:static\s+)?SoundRecord(\d+)\s+(snd_[A-Za-z0-9_]+)\s*=\s*"
        r"\{(.*?)\};", re.S)
    for path in sorted((ROOT / "src").rglob("*.c")):
        for match in pattern.finditer(path.read_text(encoding="utf-8")):
            declared, name, body = match.groups()
            data = bytes(int(token, 0) for token in
                         re.findall(r"0x[0-9a-fA-F]+|\d+", body))
            if len(data) != int(declared):
                raise ValueError("%s has %d bytes, expected %s" %
                                 (name, len(data), declared))
            if struct.unpack(">H", data[:2])[0] != len(data) - 2:
                raise ValueError("%s has an invalid byte-count header" % name)
            yield name, path.relative_to(ROOT).as_posix(), data


def decode_square(payload):
    if payload[:2] != b"\xff\xff":
        raise ValueError("not an swMode buffer")
    tones = []
    cursor = 2
    while cursor + 6 <= len(payload):
        count, amplitude, duration = struct.unpack(">HHH", payload[cursor:cursor + 6])
        cursor += 6
        if count == amplitude == duration == 0:
            break
        tones.append({
            "count": count,
            "frequency_hz": round(SQUARE_COUNT_CLOCK / count, 3),
            "amplitude": amplitude,
            "duration_ticks": duration,
            "duration_seconds": round(duration / 60.0, 6),
        })
    if cursor != len(payload):
        raise ValueError("swMode buffer has trailing or incomplete data")
    return tones


def render_square(tones, sample_rate=22050):
    output = bytearray()
    phase = 0.0
    for tone in tones:
        frames = round(tone["duration_seconds"] * sample_rate)
        step = tone["frequency_hz"] / sample_rate
        level = min(127, tone["amplitude"] // 2)
        for unused in range(frames):
            output.append(128 + level if phase < 0.5 else 128 - level)
            phase = (phase + step) % 1.0
    return sample_rate, bytes(output)


def decode_free_form(payload):
    if len(payload) < 7 or payload[:2] != b"\0\0":
        raise ValueError("not an ffMode buffer")
    count_fixed = struct.unpack(">I", payload[2:6])[0]
    waveform = payload[6:]
    sample_rate = HORIZONTAL_RATE * count_fixed / 65536.0
    return {
        "mode": "ffMode",
        "count_fixed_raw": count_fixed,
        "count_fixed": round(count_fixed / 65536.0, 8),
        "horizontal_rate_hz": round(HORIZONTAL_RATE, 3),
        "waveform_bytes": len(waveform),
        "playback_rate_hz": round(sample_rate, 3),
        "duration_seconds": round(len(waveform) / sample_rate, 6),
    }, max(1, round(sample_rate)), waveform


def write_audio(stem, sample_rate, unsigned_samples):
    wav_path = OUT / (stem + ".wav")
    with wave.open(str(wav_path), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(1)
        output.setframerate(sample_rate)
        output.writeframes(unsigned_samples)

    signed_samples = bytes((sample - 128) & 0xff for sample in unsigned_samples)
    aiff_path = OUT / (stem + ".aiff")
    with aifc.open(str(aiff_path), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(1)
        output.setframerate(sample_rate)
        output.writeframes(signed_samples)
    return wav_path.name, aiff_path.name


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    records = []
    for name, source, data in source_records():
        payload = data[2:]
        record = {"name": name, "source": source, "bytes": len(data),
                  "driver_buffer_bytes": len(payload)}
        if payload[:2] == b"\xff\xff":
            tones = decode_square(payload)
            sample_rate, samples = render_square(tones)
            record.update({"mode": "swMode", "tones": tones,
                           "preview_note": "Host-rendered square-wave preview"})
        else:
            decoded, sample_rate, samples = decode_free_form(payload)
            record.update(decoded)
            record["preview_note"] = "Original unsigned 8-bit FreeWave bytes"
        wav_name, aiff_name = write_audio(name, sample_rate, samples)
        record["wav"] = wav_name
        record["aiff"] = aiff_name
        (OUT / (name + ".json")).write_text(
            json.dumps(record, indent=2) + "\n", encoding="utf-8")
        records.append(record)

    (OUT / "index.json").write_text(
        json.dumps({"format": "Macintosh Sound Driver synthesizer buffers",
                    "records": records}, indent=2) + "\n", encoding="utf-8")
    print("decoded %d Sound Driver records (%d swMode, %d ffMode)" %
          (len(records), sum(r["mode"] == "swMode" for r in records),
           sum(r["mode"] == "ffMode" for r in records)))


if __name__ == "__main__":
    main()
