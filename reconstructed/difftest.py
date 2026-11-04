#!/usr/bin/env python3
"""Lock-step differential test: original GATO.PRG against the Lattice C 3.04 rebuild.

Both programs run under Hatari with the same deterministic inputs:

* TickCount() is patched in RAM into a counter that advances by --step per call,
  so game time depends only on how often the code asks for it, not on how fast
  the code runs.
* At the first sub_update after setup a one-shot breakpoint loads the same
  seven saved-game blocks into both programs, resets the clock, g_last_tick and
  mission_tick's local last_tick, and sets the XBIOS Random seed ($0EB0, TOS 1.04).
* At every game_tick entry a tracing breakpoint dumps the saved-game blocks and the
  time-step globals to the Hatari log.

The start state comes from the original: Mission > New Mission, then battery,
flank and rudder right. Dumps are compared pass by pass and the first difference
is reported by block and offset.

    python3 reconstructed/difftest.py [--passes 200] [--step 1] [--keys byl]
"""

from __future__ import annotations

import argparse
import re
import shutil
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from hatari_check import HATARI, TOS, Hatari, find_game_state, find_text_base  # noqa: E402

OUT = ROOT / "reconstructed" / "lc304" / "difftest"
SEED_ADDR = 0x0EB0           # TOS 1.04 XBIOS Random seed (_rseed)
CLOCK0 = 0x10000
SEED = 0x12345678

# Saved-game blocks in file order (FORMATS.md, GAME0-GAME5): name, size.
BLOCKS = [("GameState", 3658), ("g_status", 52), ("g_condition", 40), ("g_sub_settings", 11),
          ("g_ship_settings", 17), ("g_name_used", 178), ("g_progress", 26)]
TIMING = ["g_ship_dt", "g_dt", "g_last_tick", "g_dt_ticks"]


def global_addresses() -> tuple[dict, dict]:
    """Ghidra addresses of the original's globals (gato.h) and text offsets in the rebuild (GATO.MAP)."""
    header = (ROOT / "reconstructed" / "src" / "gato.h").read_text().split("/* ---- Globals ---- */", 1)[1]
    orig = {}
    for m in re.finditer(r"/\* ([0-9a-f]+) \*/ extern (.+?);", header):
        name = re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*$", m.group(2))
        if name:
            orig[name[0]] = int(m.group(1), 16)
    mapped = {}
    for line in open(ROOT / "reconstructed" / "lc304" / "GATO.MAP", errors="replace"):
        m = re.match(r"^([0-9A-F]{8})\s+(\S+)\s+(TEXT|DATA|UDATA|BSS)\s", line)
        if m:
            mapped[m.group(2).upper()] = int(m.group(1), 16)
    return orig, mapped


ORIG_GLOBALS, MAP = global_addresses()

# Per-build code addresses as text offsets, and mission_tick's last_tick local.
BUILDS = {
    "original": dict(tickcount=0x0DD6, game_tick=0x33FC, sub_update=0x3542, last_tick=-0x08),
    "rebuilt": dict(tickcount=MAP["TICKCOUNT"], game_tick=MAP["GAME_TICK"], sub_update=MAP["SUB_UPDATE"],
                    last_tick=-0x1E),
}


def global_addr(label: str, tbase: int, name: str) -> int:
    if label == "original":
        return tbase + ORIG_GLOBALS[name] - 0x10000
    return tbase + MAP[name.upper()]


def boot(label: str, work: Path) -> tuple[Hatari, int]:
    if work.exists():
        shutil.rmtree(work)
    game_dir = work / "C" / "GATO"
    game_dir.mkdir(parents=True)
    for source in (ROOT / "extracted" / "GATO").iterdir():
        if source.is_file():
            shutil.copy2(source, game_dir / source.name)
    if label == "rebuilt":
        shutil.copy2(ROOT / "reconstructed" / "lc304" / "GATO.PRG", game_dir / "GATO.PRG")
    (work / "empty.cfg").write_text("")
    h = Hatari(str(work), HATARI, TOS, extra=Hatari.FAST)
    h.wait(200)
    h.fast(1300)
    tbase = find_text_base(h)
    h.type("0603\n")
    h.wait(30)
    h.type("y")
    h.wait(400)
    h.click(267, 128, 300)                # loadout dialog: OK
    h.park()
    return h, tbase


def make_start_state(args) -> Path:
    """Run the original into a mission with the controls set, and dump the seven blocks."""
    work = OUT / args.start
    h, tbase = boot("original", work)
    try:
        h.menu(370, 15)                   # Mission > New Mission
        h.fast(6000)                      # the orders in Morse
        h.type(" ")
        h.wait(120)
        h.park()
        h.click(267, 128, 120)            # a Mine mission's loadout dialog, if any
        h.park()
        for key in args.keys:                 # "." waits 300 frames
            if key == ".":
                h.wait(300)
            else:
                h.type(key)
                h.wait(30)
        h.wait(300)
        gs = find_game_state(h)
        h.cmd("pause")
        for name, size in BLOCKS:
            addr = gs if name == "GameState" else global_addr("original", tbase, name)
            h.cmd("debug savebin %s.bin $%x %d" % (name, addr, size))
        h.cmd("resume")
        orders = h.mem(gs + 0x4BC, 256).split(b"\0")[0].decode("latin1")
        print("start state: mission orders %r" % orders[:70])
    finally:
        h.quit()
    return work


def run(label: str, start: Path, args) -> list[dict]:
    work = OUT / label
    h, tbase = boot(label, work)
    b = BUILDS[label]
    try:
        gs = find_game_state(h)
        for name, _ in BLOCKS:
            shutil.copy2(start / ("%s.bin" % name), work / ("%s.bin" % name))
        apply_edits(work, args)
        # mission_tick calls game_tick, so at game_tick's first instruction A6 is mission_tick's frame.
        entry = tbase + b["game_tick"]
        (work / "regs.txt").write_text("r\n")
        h.cmd("debug b pc = $%x :trace :quiet :once :file regs.txt" % entry)
        mark = len(h.log())
        h.wait(400)
        a6 = None
        for line in h.log()[mark:].splitlines():
            m = re.search(r"A6 ([0-9A-F]{8})", line)
            if m:
                a6 = int(m.group(1), 16)
        if a6 is None:
            h.shot("no-hit")
            h.wait(5)
            raise RuntimeError("%s: no hit at game_tick $%x" % (label, entry))
        tick = tbase + b["tickcount"]
        clock = tick + 14
        # addq.l #step,clock ; move.l clock,d0 ; rts  (step 8 encodes as 0)
        patch = [0x50B9 | ((args.step & 7) << 9), clock >> 16, clock & 0xFFFF,
                 0x2039, clock >> 16, clock & 0xFFFF, 0x4E75]
        commands = ["loadbin %s.bin $%x" % (name, gs if name == "GameState" else global_addr(label, tbase, name))
                    for name, _ in BLOCKS]
        commands += [
            "w w $%x %s" % (tick, " ".join("$%x" % w for w in patch)),
            "w l $%x $%x" % (clock, CLOCK0),
            "w l $%x $%x" % (a6 + b["last_tick"], CLOCK0),
            "w l $%x $%x" % (global_addr(label, tbase, "g_last_tick"), CLOCK0),
            "w l $%x $%x" % (SEED_ADDR, SEED),
            "m $%x-$%x" % (tick, tick + 18),
        ]
        (work / "start.txt").write_text("\n".join(commands) + "\n")
        dumps = [("GameState", gs, 3658)] + [(n, global_addr(label, tbase, n), s) for n, s in BLOCKS[1:]]
        dumps += [(n, global_addr(label, tbase, n), 4) for n in TIMING] + [("clock", clock, 4)]
        (work / "dump.txt").write_text("r\n" + "".join("m $%x-$%x\n" % (a, a + s) for _, a, s in dumps))
        mark = len(h.log())
        # a second breakpoint at the same address would never fire, so start from sub_update
        h.cmd("debug b pc = $%x :trace :quiet :once :file start.txt" % (tbase + b["sub_update"]))
        h.wait(2)                         # let the start breakpoint fire before dumping
        h.cmd("debug b pc = $%x :trace :quiet :file dump.txt" % (tbase + b["game_tick"]))
        h.turbo(True)
        seen, stalled, alerts = 0, 0, 0
        for _ in range(400):
            h.wait(250)
            count = h.log()[mark:].count("\n  D0 ")
            if count > args.passes + 2:
                break
            stalled = stalled + 1 if count == seen else 0
            seen = count
            if stalled >= 2:                  # an alert or report waits for the player: answer it
                h.turbo(False)
                h.shot("stall%d" % alerts)
                h.type("\n")
                h.wait(30)
                h.type(" ")
                h.park()
                h.turbo(True)
                alerts += 1
                stalled = 0
                if alerts > args.max_alerts:
                    break
        print("%s: answered %d stalls" % (label, alerts))
        h.cmd("debug bc all")
        log = h.log()[mark:]
    finally:
        h.quit()
    return parse(log, tick, dumps, label)


def apply_edits(work: Path, args) -> None:
    """--set BLOCK+OFFSET:SIZE=VALUE (SIZE b, w or l) and --near N on the copied start blocks."""
    edits = list(args.set)
    if args.near is not None:
        gs = (work / "GameState.bin").read_bytes()
        ship = 0x5C8 + 242 * args.ship
        x, y = struct.unpack(">ii", gs[ship + 202:ship + 210])
        edits += ["GameState+0x476:l=%d" % (x + args.near), "GameState+0x47A:l=%d" % y,
                  "GameState+0x482:w=%d" % ((x + args.near) // 10), "GameState+0x484:w=%d" % (y // 10)]
    for edit in edits:
        m = re.fullmatch(r"(\w+)\+(0x[0-9a-fA-F]+|\d+):([bwl])=(-?(?:0x[0-9a-fA-F]+|\d+))", edit)
        if not m:
            raise SystemExit("bad --set %r" % edit)
        path = work / ("%s.bin" % m.group(1))
        data = bytearray(path.read_bytes())
        off, fmt = int(m.group(2), 0), {"b": ">B", "w": ">H", "l": ">I"}[m.group(3)]
        bits = 8 * struct.calcsize(fmt)
        struct.pack_into(fmt, data, off, int(m.group(4), 0) & ((1 << bits) - 1))
        path.write_bytes(bytes(data))


def parse(log: str, tick: int, dumps, label: str) -> list[dict]:
    """Split the log at game_tick hits (each dump starts with a register dump) and rebuild the blocks.
    Dumps before the start breakpoint (recognised by its read-back of the patched TickCount) are dropped."""
    m = re.search(r"(?mi)^%08x: 5[0-9a-f] b9" % tick, log)
    if not m:
        raise RuntimeError("%s: the start breakpoint never fired" % label)
    chunks = log[m.end():].split("\n  D0 ")[1:]
    out = []
    for chunk in chunks:
        mem = {}
        for line in chunk.splitlines():
            m = re.match(r"^([0-9A-Fa-f]{8}): ((?:[0-9a-f]{2} ){1,16})", line)
            if m:
                a = int(m.group(1), 16)
                for i, byte in enumerate(m.group(2).split()):
                    mem[a + i] = int(byte, 16)
        snap = {}
        for name, addr, size in dumps:
            data = [mem.get(addr + i) for i in range(size)]
            if None in data:
                break
            snap[name] = bytes(data)
        else:
            out.append(snap)
    return out


def s32(data: bytes) -> int:
    return struct.unpack(">i", data)[0]


def compare(a: list[dict], b: list[dict], limit: int) -> None:
    n = min(len(a), len(b))
    print("passes dumped: original %d, rebuilt %d" % (len(a), len(b)))
    first = None
    for i in range(n):
        diffs = []
        for name in a[i]:
            x, y = a[i][name], b[i][name]
            offs = [k for k in range(len(x)) if x[k] != y[k]]
            if offs:
                diffs.append((name, offs))
        if diffs and first is None:
            first = i
        if diffs and i - first < limit:
            print("pass %d:" % i)
            for name, offs in diffs:
                spans = []
                for k in offs:
                    if spans and k <= spans[-1][1] + 1:
                        spans[-1][1] = k
                    else:
                        spans.append([k, k])
                for lo, hi in spans[:12]:
                    print("  %-15s +0x%03x..0x%03x original %s rebuilt %s"
                          % (name, lo, hi, a[i][name][lo:hi + 1].hex(), b[i][name][lo:hi + 1].hex()))
    if n > 1:
        moved = {name: sum(1 for k in range(len(a[0][name])) if a[0][name][k] != a[n - 1][name][k]) for name in a[0]}
        print("bytes that changed during the run (original):", {k: v for k, v in moved.items() if v})
        g0, g1 = a[0]["GameState"], a[n - 1]["GameState"]
        ship = 0x5C8 + 242 + 202                         # ship slot 1, X and Y
        print("sub x,y %s -> %s; heading %d -> %d; battery %d -> %d; ship 1 x,y %s -> %s"
              % (struct.unpack(">ii", g0[0x476:0x47E]), struct.unpack(">ii", g1[0x476:0x47E]),
                 s32(g0[0x3F0:0x3F4]), s32(g1[0x3F0:0x3F4]), s32(g0[0x426:0x42A]), s32(g1[0x426:0x42A]),
                 struct.unpack(">ii", g0[ship:ship + 8]), struct.unpack(">ii", g1[ship:ship + 8])))
    if first is None:
        print("IDENTICAL: all %d passes match byte for byte" % n)
    timing = [(s32(a[i]["clock"]), s32(b[i]["clock"])) for i in range(min(n, 5))]
    print("clock at the first passes (original, rebuilt):", timing)


def main() -> None:
    p = argparse.ArgumentParser()
    p.add_argument("--passes", type=int, default=200)
    p.add_argument("--step", type=int, default=1, help="TickCount advance per call, 1-8")
    p.add_argument("--keys", default="byl", help="keys pressed in the original before the dump")
    p.add_argument("--limit", type=int, default=3, help="differing passes to print")
    p.add_argument("--reuse-start", action="store_true")
    p.add_argument("--start", default="start", help="name of the start-state directory")
    p.add_argument("--set", action="append", default=[], metavar="BLOCK+OFF:SIZE=VALUE",
                   help="edit the start state, e.g. g_status+0x22:b=9 (level 9)")
    p.add_argument("--near", type=int, help="put the sub this far east of a ship (map units)")
    p.add_argument("--max-alerts", type=int, default=20)
    p.add_argument("--ship", type=int, default=1, help="ship slot for --near")
    args = p.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    start = OUT / args.start
    if not (args.reuse_start and (start / "GameState.bin").exists()):
        start = make_start_state(args)
    a = run("original", start, args)
    b = run("rebuilt", start, args)
    compare(a, b, args.limit)


if __name__ == "__main__":
    main()
