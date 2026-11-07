#!/usr/bin/env python3
"""Measure delay_loop in a GATO.PRG built with GATO_TIMED_DELAYS (see gato.h).

    python3 reconstructed/measure_delays.py BUILD_DIR WORK_DIR [FRAMES]

BUILD_DIR holds that build's GATO.PRG and GATO.MAP. The script boots it in Hatari, enters the game,
chooses Mission > New Mission (its orders come in Morse code), and logs _hz200 at every entry to
delay_loop and at its return, with the count. It prints, per count, the ticks counted between the
two and the original loop's time on an 8 MHz ST (68 cycles a pass at 8.0107 MHz). A wait ends just
after a tick, so the ticks counted are half a tick more than the time waited.
"""
import re, shutil, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from hatari_check import HATARI, TOS, Hatari, find_text_base
build = Path(sys.argv[1])
m = (build / "GATO.MAP").read_text(errors="replace")
entry = int(re.search(r"^                    ([0-9A-F]{8})    DELAY_LOOP$", m, re.M).group(1), 16)
text = (build / "GATO.PRG").read_bytes()[0x1c:]
ret = text.index(b"\x4e\x75", entry)          # its rts
work = Path(sys.argv[2])
if work.exists(): shutil.rmtree(work)
game = work / "C" / "GATO"; game.mkdir(parents=True)
for f in (ROOT / "extracted" / "GATO").iterdir():
    if f.is_file(): shutil.copy2(f, game / f.name)
shutil.copy2(build / "GATO.PRG", game / "GATO.PRG")
(work / "empty.cfg").write_text("")
(work / "in.txt").write_text("m $4ba-$4be\nm a7\n")
(work / "out.txt").write_text("m $4ba-$4be\n")
h = Hatari(str(work), HATARI, TOS, extra=Hatari.FAST)
try:
    h.wait(200); h.fast(1300)
    tb = find_text_base(h)
    h.cmd("debug b pc = $%x :trace :quiet :file in.txt" % (tb + entry))
    h.cmd("debug b pc = $%x :trace :quiet :file out.txt" % (tb + ret))
    h.type("0603\n"); h.wait(30); h.type("y"); h.wait(400)
    h.cmd("mouse abs 267 128"); h.cmd("button left down"); h.wait(10); h.cmd("button left up")
    h.cmd("mouse abs 300 120")
    h.wait(300)
    h.menu(370, 15)                         # Mission > New Mission: the orders in Morse code
    h.wait(int(sys.argv[3]) if len(sys.argv) > 3 else 3000)
    h.shot("end")
    h.wait(5)
    log = h.log()
    (work / "full.log").write_text(log)
finally:
    h.quit()
calls, start, count = [], None, None
lines = log.splitlines()
for k, line in enumerate(lines):
    a = re.match(r"^000004BA: ((?:[0-9a-f]{2} ){4})", line)
    if not a:
        continue
    v = int(a.group(1).replace(" ", ""), 16)
    nxt = lines[k + 1] if k + 1 < len(lines) else ""
    s = re.match(r"^[0-9A-F]{8}: ((?:[0-9a-f]{2} ){8})", nxt)
    if s and not nxt.startswith("000004BA"):     # the entry: the stack dump follows
        start, count = v, int(s.group(1).replace(" ", "")[8:16], 16)
    elif start is not None:
        calls.append((count, v - start))
        start = None
from collections import defaultdict
by = defaultdict(list)
for c, t in calls: by[c].append(t)
print("calls:", len(calls))
for c in sorted(by):
    ts = by[c]; want = c * 68 / 8010700 * 200
    print("count %6d  calls %3d  ticks: mean %.2f min %d max %d   original %.2f ticks = %.1f ms, measured %.1f ms"
          % (c, len(ts), sum(ts) / len(ts), min(ts), max(ts), want, want * 5, sum(ts) / len(ts) * 5))
