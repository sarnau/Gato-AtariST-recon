#!/usr/bin/env python3
"""Decode the C64 Gato speech files SP1-SP8 and write each phrase as a WAV.

Usage: python3 -I tools/c64_speech.py SRC_DIR [DST_DIR]

Each SPn.prg loads at $4000 and is played by PLAY/FIND ($C000, SYS 49152 with
the phrase number in $97 and the volume reduction in $FD). Layout, from the
player's code:

  $4000 + 4*i  u16 start, u16 end (little-endian) of phrase i
  $4100        u16 end of the sample data (the last byte + 1)
  $4103        u8  number of phrases n
  $4108        u8  0 = blank the screen while playing (no bad lines)
  $410A        u8  timer threshold: one bit is played each time CIA 2 timer A,
                   restarted from $FFFF, drops below $xxNN (about 0xFF-NN cycles
                   plus loop overhead)
  $410B        u8 x n  phrase ids, looked up against $97
  $414B        sample data

The data are 1-bit samples in frames: one control byte, then 16 bytes of
bits (msb first). For each bit the player writes $49 (test bit set: output
high) or $41 (test bit clear: output low) to SID voice 1's control register.
The control byte sets the SID volume: c < 16 -> 15 - vol, else c - vol
(vol from $FD, MSNS pokes 6), at least 1. All control bytes in SP1-SP8 are
0-15, so as coded the player always plays at 15 - vol and ignores them; they
look like a recorded amplitude envelope (cmp #$10 / bcs where bcc was meant?).
With --envelope the WAVs use them as the amplitude instead.

Usage: python3 -I tools/c64_speech.py SRC_DIR [DST_DIR] [--envelope]
"""
import os
import struct
import sys
import wave

PAL_CLOCK = 985248
CYCLES_EXTRA = 14     # poll loop granularity + restart and shift code (estimate)


def decode(d):
    w = lambda a: d[a - 0x4000] | d[a - 0x4000 + 1] << 8
    n = d[0x103]
    ids = list(d[0x10B:0x10B + n])
    rate = d[0x10A]
    phrases = []
    for i in range(n):
        s, e = w(0x4000 + 4 * i), w(0x4002 + 4 * i)
        phrases.append((i, ids[i], s, e))
    return dict(n=n, ids=ids, rate=rate, blank=d[0x108] == 0,
                end=w(0x4100), phrases=phrases)


def render(d, s, e, vol=6, envelope=False):
    """Follow the player: control byte, then 16 data bytes, until (ptr) >= end."""
    out = bytearray()
    p = s - 0x4000

    def level(c):
        if envelope:
            return max(c & 15, 1)
        v = 15 if c < 16 else c
        v = v - vol if c >= 16 else 15 - vol
        return 1 if v <= 0 else min(v, 15)
    amp = level(d[p])
    cnt = 16
    while True:
        p += 1
        if p >= e - 0x4000 or p >= len(d):
            break
        b = d[p]
        for bit in range(8):
            v = amp * 8 if b & (0x80 >> bit) else -amp * 8
            out.append(128 + v)
        cnt -= 1
        if cnt == 0:
            p += 1
            if p >= len(d):
                break
            amp = level(d[p])
            cnt = 16
    return bytes(out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    envelope = "--envelope" in sys.argv
    src = args[0]
    dst = args[1] if len(args) > 1 else None
    if dst:
        os.makedirs(dst, exist_ok=True)
    for k in range(1, 9):
        raw = open(os.path.join(src, "SP%d.prg" % k), "rb").read()
        la, d = raw[0] | raw[1] << 8, raw[2:]
        assert la == 0x4000
        h = decode(d)
        cycles = (0x100 - h["rate"]) + CYCLES_EXTRA
        hz = round(PAL_CLOCK / cycles)
        print("SP%d: %d bytes, %d phrases, ids %s, rate byte $%02X (~%d Hz), "
              "data end $%04X (file end $%04X)" %
              (k, len(d), h["n"], h["ids"], h["rate"], hz, h["end"],
               0x4000 + len(d)))
        for i, pid, s, e in h["phrases"]:
            pcm = render(d, s, e, envelope=envelope)
            print("   phrase %d (id %d): $%04X-$%04X, %d bytes, %.2f s" %
                  (i, pid, s, e, e - s, len(pcm) / hz))
            if dst:
                with wave.open(os.path.join(dst, "SP%d_%d.wav" % (k, i)), "wb") as wv:
                    wv.setnchannels(1)
                    wv.setsampwidth(1)
                    wv.setframerate(hz)
                    wv.writeframes(pcm)


if __name__ == "__main__":
    main()
