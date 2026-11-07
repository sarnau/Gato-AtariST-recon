#!/usr/bin/env python3
"""Lock-step differential test: original GATO.PRG against the Lattice C 3.04 rebuild.

Both programs run under Hatari with the same deterministic inputs:

* TickCount() is patched in RAM into a counter that advances by --step per call,
  so game time depends only on how often the code asks for it, not on how fast
  the code runs.
* At game_tick's second instruction a one-shot breakpoint loads the same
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
import os
import re
import shutil
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from hatari_check import HATARI, SCAN, TOS, Hatari, find_game_state, find_text_base  # noqa: E402

OUT = ROOT / "reconstructed" / "lc304" / "difftest"
# The rebuild under test: lc304/ unless GATO_BUILD names another directory with a GATO.PRG and GATO.MAP
# (a build with GATO_TIMED_DELAYS, say).
BUILD = Path(os.environ["GATO_BUILD"]).resolve() if os.environ.get("GATO_BUILD") else ROOT / "reconstructed" / "lc304"
SEED_ADDR = 0x0EB0           # TOS 1.04 XBIOS Random seed (_rseed)
CLOCK0 = 0x10000
SEED = 0x12345678

# Saved-game blocks in file order (FORMATS.md, GAME0-GAME5): name, size.
BLOCKS = [("GameState", 3658), ("g_status", 52), ("g_condition", 40), ("g_sub_settings", 11),
          ("g_ship_settings", 17), ("g_name_used", 178), ("g_progress", 26)]
TIMING = ["g_ship_dt", "g_dt", "g_last_tick", "g_dt_ticks"]
# What the view window last drew: the periscope/bridge targets, sorted by distance.
VIEW = [("view_distance", 40), ("view_bearing", 40), ("view_object", 40), ("view_count", 4)]


def global_addresses() -> tuple[dict, dict]:
    """Ghidra addresses of the original's globals (gato.h) and text offsets in the rebuild (GATO.MAP)."""
    header = (ROOT / "reconstructed" / "src" / "gato.h").read_text().split("/* ---- Globals ---- */", 1)[1]
    orig = {}
    for m in re.finditer(r"/\* ([0-9a-f]+) \*/ extern (.+?);", header):
        name = re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*$", m.group(2))
        if name:
            orig[name[0]] = int(m.group(1), 16)
    # Static variables inside functions carry the original's address as a comment.
    for path in (ROOT / "reconstructed" / "src").rglob("*.c"):
        for m in re.finditer(r"(?m)^  static [^;]*?\b(\w+)(?:\[[^\]]*\])*\s*(?:=[^;]*)?;\s*/\* ([0-9a-f]{8})", path.read_text()):
            orig[m.group(1)] = int(m.group(2), 16)
    mapped = {}
    for line in open(BUILD / "GATO.MAP", errors="replace"):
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


# Static variables have no symbol in GATO.MAP: the rebuild's address is the
# absolute operand of an instruction in the one function that uses it.
# name -> (function, opcode word whose long operand is the variable)
STATIC_OPERANDS = {
    "radar_last_tick": ("RADAR_UPDATE", 0x90B9),     # sub.l radar_last_tick,d0
}


def static_operand(function: str, opcode: int) -> int:
    """Text offset of the variable a function's first `opcode abs.l` instruction uses."""
    text = (BUILD / "GATO.PRG").read_bytes()[0x1C:]
    start = MAP[function]
    for off in range(start, start + 0x100, 2):
        if struct.unpack_from(">H", text, off)[0] == opcode:
            return struct.unpack_from(">I", text, off + 2)[0]
    raise SystemExit("no $%04x in %s" % (opcode, function))


def global_addr(label: str, tbase: int, name: str) -> int:
    if label == "original":
        return tbase + ORIG_GLOBALS[name] - 0x10000
    if name in STATIC_OPERANDS:
        return tbase + static_operand(*STATIC_OPERANDS[name])
    return tbase + MAP[name.upper()]


# Where TOS 1.04 with 1 MB loads the rebuild's text (checked after boot): the coverage breakpoints go
# in before the program is loaded, so that start-up counts too.
REBUILT_TEXT = 0x12596


def coverage_points() -> dict[int, str]:
    """Text offset -> name of every game function in the rebuild, from lc304/GATO.MAP."""
    from funcpairs import rebuilt_functions
    return {off: name for name, (off, _) in rebuilt_functions().items()}


def boot(label: str, work: Path, coverage: bool = False) -> tuple[Hatari, int]:
    if work.exists():
        shutil.rmtree(work)
    game_dir = work / "C" / "GATO"
    game_dir.mkdir(parents=True)
    for source in (ROOT / "extracted" / "GATO").iterdir():
        if source.is_file():
            shutil.copy2(source, game_dir / source.name)
    if label == "rebuilt":
        shutil.copy2(BUILD / "GATO.PRG", game_dir / "GATO.PRG")
    (work / "empty.cfg").write_text("")
    h = Hatari(str(work), HATARI, TOS, extra=Hatari.FAST)
    if coverage:
        # One one-shot breakpoint per function entry, also checking the entry's first word so that
        # nothing at that address before the program is loaded counts. Whatever is left at the end never ran.
        prg = (BUILD / "GATO.PRG").read_bytes()
        for off in sorted(coverage_points()):
            word = struct.unpack_from(">H", prg, 0x1C + off)[0]
            h.cmd("debug b pc = $%x && ($%x).w = $%x :trace :quiet :once"
                  % (REBUILT_TEXT + off, REBUILT_TEXT + off, word))
    h.wait(200)
    h.fast(1300)
    tbase = find_text_base(h)
    if coverage and tbase != REBUILT_TEXT:
        raise RuntimeError("coverage: text at $%x, not $%x" % (tbase, REBUILT_TEXT))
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
    coverage = bool(args.coverage) and label == "rebuilt"
    h, tbase = boot(label, work, coverage)
    b = BUILDS[label]
    try:
        gs = find_game_state(h)
        for name, _ in BLOCKS:
            shutil.copy2(start / ("%s.bin" % name), work / ("%s.bin" % name))
        apply_edits(work, args)
        if args.action:
            status = bytearray((work / "g_status.bin").read_bytes())
            if args.time_scale is None:
                args.time_scale = status[0x21]
            status[0x21] = 0                  # frozen: g_dt and g_ship_dt are 0 while the action runs
            (work / "g_status.bin").write_bytes(bytes(status))
        # mission_tick calls game_tick, so at game_tick's first instruction A6 is mission_tick's frame.
        entry = tbase + b["game_tick"]
        (work / "regs.txt").write_text("r\n")
        h.cmd("debug b pc = $%x :trace :quiet :once :file regs.txt" % entry)
        a6 = None
        for attempt in range(2):
            mark = len(h.log())
            h.wait(400)
            for line in h.log()[mark:].splitlines():
                m = re.search(r"A6 ([0-9A-F]{8})", line)
                if m:
                    a6 = int(m.group(1), 16)
            if a6 is not None or attempt:
                break
            h.click(267, 128, 120)            # a slow boot: the loadout dialog was not up yet for boot's click
            h.park()
            h.cmd("debug b pc = $%x :trace :quiet :once :file regs.txt" % entry)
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
            "w l $%x $%x" % (global_addr(label, tbase, "radar_last_tick"), CLOCK0),
            "w l $%x 0" % global_addr(label, tbase, "g_ship_dt"),   # mission_tick set it before the load
            "w l $%x $%x" % (SEED_ADDR, SEED),
            "m $%x-$%x" % (tick, tick + 18),
        ]
        (work / "start.txt").write_text("\n".join(commands) + "\n")
        dumps = [("GameState", gs, 3658)] + [(n, global_addr(label, tbase, n), s) for n, s in BLOCKS[1:]]
        dumps += [(n, global_addr(label, tbase, n), 4) for n in TIMING] + [("clock", clock, 4)]
        dumps += [(n, global_addr(label, tbase, n), size) for n, size in VIEW]
        (work / "dump.txt").write_text("r\n" + "".join("m $%x-$%x\n" % (a, a + s) for _, a, s in dumps))
        mark = len(h.log())
        # At the instruction after game_tick's link: a fixed point before any ship slot runs (a second
        # breakpoint on game_tick itself would never fire, and the next sub_update could be any slot's).
        h.cmd("debug b pc = $%x :trace :quiet :once :file start.txt" % (tbase + b["game_tick"] + 4))
        h.wait(2)                         # let the start breakpoint fire before dumping
        if args.action:
            for _ in range(50):
                if re.search(r"(?mi)^%08x: 5[0-9a-f] b9" % tick, h.log()[mark:]):
                    break
                h.wait(20)
            ctx = dict(h=h, work=work, label=label, tbase=tbase, gs=gs, start=start, args=args)
            artifacts = ACTIONS[args.action](ctx)
            base = (h.mem(0xFF8201, 1)[0] << 16) | (h.mem(0xFF8203, 1)[0] << 8)
            clock1 = CLOCK0 + 0x100000
            frozen = frozen_values(work)
            # first a snapshot and the screen at this fixed point of the pass, then the resync itself
            resync = ["m $%x-$%x" % (a, a + sz) for _, a, sz in dumps]
            resync += ["savebin at-resync.scr $%x 32000" % base]
            resync += [
                "w l $%x $%x" % (clock, clock1),
                "w l $%x $%x" % (a6 + b["last_tick"], clock1),
                "w l $%x $%x" % (global_addr(label, tbase, "g_last_tick"), clock1),
                "w l $%x $%x" % (global_addr(label, tbase, "radar_last_tick"), clock1),
                "w l $%x 0" % global_addr(label, tbase, "g_ship_dt"),
                "w l $%x $%x" % (SEED_ADDR, SEED),
                "w b $%x $%x" % (global_addr(label, tbase, "g_status") + 0x21, args.time_scale),
                "w l $%x $%x" % (global_addr(label, tbase, "g_status") + 4, frozen["detection"] & 0xFFFFFFFF),
                "w l $%x $%x" % (global_addr(label, tbase, "g_progress"), frozen["mission_clock"] & 0xFFFFFFFF),
                "w l $%x $%x $%x" % (gs + 0x41C, frozen["radar_angle"] & 0xFFFFFFFF,
                                     frozen["radar_drawn"] & 0xFFFFFFFF),
            ]
            resync += ["w w $%x 0" % (gs + off) for off in ECHO_TIMERS]
            resync += [
                "m $%x-$%x" % (tick, tick + 18),
            ]
            (work / "resync.txt").write_text("\n".join(resync) + "\n")
            mark = len(h.log())
            h.cmd("debug b pc = $%x :trace :quiet :once :file resync.txt" % (tbase + b["game_tick"] + 4))
            if "last_step" in ctx:
                ctx["last_step"]()
            if os.environ.get("TRACE_TICKS"):
                # Diagnosis: log the stack at every TickCount call of the first ~3 passes after the resync
                # (the return address shows the caller), to find where the two programs' passes part.
                (work / "ticks.txt").write_text("m a7\n")
                h.cmd("debug b pc = $%x && ($%x).l > $%x && ($%x).l < $%x :trace :file ticks.txt"
                      % (tick, clock, clock1 - 1, clock, clock1 + 130))
            h.wait(2)
            for _ in range(50):
                segment = h.log()[mark:]
                marker = re.search(r"(?mi)^%08x: 5[0-9a-f] b9" % tick, segment)
                if marker:
                    break
                h.wait(20)
            snapshot = parse_memory(segment[:marker.start()] if marker else "", dumps)
            ACTION_RESULTS[label] = dict(snapshot=snapshot, artifacts=artifacts + [work / "at-resync.scr"])
        h.cmd("debug b pc = $%x :trace :quiet :file dump.txt" % (tbase + b["game_tick"]))
        h.turbo(True)
        seen, stalled, alerts, retried = 0, 0, 0, False
        answers = [a for a in (args.answers or "").split(",") if a]
        for _ in range(400):
            h.wait(250)
            count = h.log()[mark:].count("\n  D0 ")
            if count > args.passes + 2:
                break
            if count != seen:
                retried = False
            stalled = stalled + 1 if count == seen else 0
            seen = count
            # An alert or report waits for the player: answer it. 1,000 frames without a new pass, since a
            # pass with a long animation (a torpedo's plume, depth charges) can take over 500, and an answer
            # (a Return) given to a program that is not waiting is a key event, one more TickCount.
            if stalled >= 4:
                h.turbo(False)
                h.shot("stall%d" % alerts)
                if answers:                   # --answers: this stall's answer, in order
                    answer = answers.pop(0)
                    if answer == "ret":
                        h.type("\n")
                        h.wait(30)
                    else:
                        h.click(*map(int, answer.split(":")), 60)
                    retried = True            # so that the next default answer is Return
                elif retried:                   # Return did not close it: the loadout dialog's OK
                    h.click(267, 128, 30)
                else:                         # Return only: any other key would reach the game on a
                    h.type("\n")            # pass that differs between the two programs
                    h.wait(30)
                retried = not retried
                h.park()
                h.turbo(True)
                alerts += 1
                stalled = 0
                if alerts > args.max_alerts:
                    break
        print("%s: answered %d stalls" % (label, alerts))
        if coverage:
            write_coverage(h, tbase, args.coverage)
        h.cmd("debug bc all")
        log = h.log()[mark:]
    finally:
        h.quit()
    return parse(log, tick, dumps, label)


def write_coverage(h: Hatari, tbase: int, name: str) -> None:
    """The functions whose one-shot breakpoint has gone ran: one name a line, in coverage/NAME.txt."""
    _, lines = h.cmd("debug b")
    if not lines:                             # the listing went to the log instead of the reply
        lines = h.log().splitlines()[-400:]
    armed = {int(m.group(1), 16) for line in lines for m in [re.search(r"pc = \$([0-9a-f]+) && ", line, re.I)] if m}
    points = coverage_points()
    ran = sorted(name_ for off, name_ in points.items() if tbase + off not in armed)
    (OUT / "coverage").mkdir(exist_ok=True)
    (OUT / "coverage" / ("%s.txt" % name)).write_text("".join(n + "\n" for n in ran))
    print("coverage: %d of %d functions ran" % (len(ran), len(points)))


def apply_edits(work: Path, args) -> None:
    """--set BLOCK+OFFSET:SIZE=VALUE (SIZE b, w or l) and --near N on the copied start blocks."""
    edits = scenario_edits(work, args) + list(args.set)
    if args.near is not None and args.scenario != "approach":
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


def parse_memory(text: str, dumps) -> dict:
    mem = {}
    for line in text.splitlines():
        m = re.match(r"^([0-9A-Fa-f]{8}): ((?:[0-9a-f]{2} ){1,16})", line)
        if m:
            a = int(m.group(1), 16)
            for i, byte in enumerate(m.group(2).split()):
                mem[a + i] = int(byte, 16)
    return {name: bytes(mem.get(addr + i, 0) for i in range(size)) for name, addr, size in dumps}


def parse(log: str, tick: int, dumps, label: str) -> list[dict]:
    """Split the log at game_tick hits (each dump starts with a register dump) and rebuild the blocks.
    Dumps before the start breakpoint (recognised by its read-back of the patched TickCount) are dropped."""
    marks = list(re.finditer(r"(?mi)^%08x: 5[0-9a-f] b9" % tick, log))
    m = marks[-1] if marks else None          # the last start: the resync, after an action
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


# ---- Actions: UI steps run with time frozen, then a resync starts the lock-step comparison ----

ACTION_RESULTS: dict = {}
# Fields that keep changing while time is frozen (they count raw frames or radar ticks); left out of
# the snapshot taken straight after an action, and reset to their start values by the resync.
# The radar sweep also starts each ship's echo timer (ship slot +230) as it passes.
ECHO_TIMERS = [0x5C8 + 242 * k + 230 for k in range(9)]
FREE_RUNNING = {"GameState": [(0x41C, 8)] + [(off, 2) for off in ECHO_TIMERS], "g_status": [(4, 4)], "g_progress": [(0, 4)],
                "g_ship_dt": [(0, 4)], "g_dt": [(0, 4)], "g_last_tick": [(0, 4)], "g_dt_ticks": [(0, 4)],
                "clock": [(0, 4)]}
# Per action, also left out of the snapshot. New Mission is handled in whichever of game_tick's per-slot
# handle_event calls sees the click, and the rest of that pass runs ship_move for the slots after it: with
# time frozen nothing moves, but ship_move recomputes x10 and y10 from x and y, which M holds stale. So at
# the resync more or fewer ships have them recomputed in one program than in the other; the resync's own
# pass recomputes them all, and the lock-step compares them from there on.
ACTION_MASKS = {"newmission": {"GameState": [(0x5C8 + 242 * k + 222, 4) for k in range(9)]}}
CLOCK_DIAL = (8, 14, 116, 74)                 # x0, y0, x1, y1 in ST pixels: the dial showing real time
# The mouse parked at (300, 120): whether its pointer is in screen memory depends on where the pass was
PARKED_POINTER = (300, 120, 316, 136)
# The radar scope: an echo fades on its timer (ECHO_TIMERS), which counts raw frames, so during an action
# an echo pixel can be on in one program and off in the other. The timers are compared after the resync.
RADAR_SCOPE = (248, 11, 385, 74)
MASKED = [CLOCK_DIAL, PARKED_POINTER, RADAR_SCOPE]


def frozen_values(work: Path) -> dict:
    gs, st, pr = ((work / ("%s.bin" % n)).read_bytes() for n in ("GameState", "g_status", "g_progress"))
    return dict(detection=s32(st[4:8]), mission_clock=s32(pr[0:4]),
                radar_angle=s32(gs[0x41C:0x420]), radar_drawn=s32(gs[0x420:0x424]))


def grab(ctx, name: str) -> Path:
    """Raw screen memory (ST medium: 640x200, 2 planes, 160 bytes a line).

    The pointer is parked (in the masked area) first: left where the last click was, whether it is in
    screen memory depends on when the game last hid and showed it, which differs between the programs."""
    h, work = ctx["h"], ctx["work"]
    h.park()
    h.wait(20)
    base = (h.mem(0xFF8201, 1)[0] << 16) | (h.mem(0xFF8203, 1)[0] << 8)
    h.cmd("debug savebin %s.scr $%x 32000" % (name, base))
    h.shot(name)
    h.wait(5)
    return work / ("%s.scr" % name)


def close_box(h, presses=1):
    for _ in range(presses):
        h.type("\n")
        h.wait(60)
    h.park()
    h.wait(60)


def act_save(ctx):
    """File > Game 1 > Save, until GAME1 is written (a click can be lost, in either program)."""
    h, game = ctx["h"], ctx["work"] / "C" / "GATO"
    before = (game / "GAME1").read_bytes()
    (game / "GAME1").write_bytes(b"")
    for attempt in range(4):
        h.menu(90, 31)                        # File > Game 1
        h.click(400, 112, 300)                # Save
        h.park()
        if (game / "GAME1").stat().st_size:
            break
        print("%s: save, try %d" % (ctx["label"], attempt + 2))
    else:
        (game / "GAME1").write_bytes(before)
        raise RuntimeError("%s: File > Game 1 > Save did not write GAME1" % ctx["label"])
    out = ctx["work"] / "saved-GAME1"
    shutil.copy2(game / "GAME1", out)
    return [out]


def act_load(ctx):
    """Load a Game 2 built from the start blocks with the sub moved, other supplies and damage."""
    h, work = ctx["h"], ctx["work"]
    blocks = {n: bytearray((ctx["start"] / ("%s.bin" % n)).read_bytes()) for n, _ in BLOCKS}
    struct.pack_into(">ii", blocks["GameState"], 0x476, 140000, 60000)
    struct.pack_into(">hh", blocks["GameState"], 0x482, 14000, 6000)
    struct.pack_into(">i", blocks["GameState"], 0x446, 234567)          # fuel
    struct.pack_into(">i", blocks["GameState"], 0x1D2, 13)              # torpedoes
    struct.pack_into(">i", blocks["GameState"], 0x3F0, 9000)            # heading
    blocks["g_status"][0x26 + 2] = 1                                     # radar damaged
    blocks["g_status"][0x22] = 3                                         # level
    blocks["g_status"][0x21] = 0                                         # stay frozen until the resync
    (work / "C" / "GATO" / "GAME2").write_bytes(b"".join(bytes(blocks[n]) for n, _ in BLOCKS))
    level = global_addr(ctx["label"], ctx["tbase"], "g_status") + 0x22

    def load():
        h.menu(90, 39)                        # File > Game 2
        h.click(232, 112, 600)                # Load
        h.park()
        h.wait(120)
    until(ctx, load, level, 3, "the load")    # the saved level is in memory once the game has loaded
    return []


REPORTS = [("radar", 200, 15), ("exec", 200, 23), ("targetbook", 200, 31), ("timeleft", 200, 39),
           ("log", 200, 55), ("flag", 200, 63), ("view", 370, 23), ("history", 448, 23)]


def screen_lines(h):
    """Every tenth screen line from 30 to 190, below the menus, to see whether a box or page has opened."""
    base = (h.mem(0xFF8201, 1)[0] << 16) | (h.mem(0xFF8203, 1)[0] << 8)
    return [h.mem(base + y * 160, 160) for y in range(30, 200, 10)]


def menu_opens(ctx, title_x, item_y, frames, what):
    """A menu item that opens a report, page or dialog: chosen again until the screen changes, since a menu
    click can be lost. Nothing has opened when it is chosen again, so the retry cannot open it twice."""
    h = ctx["h"]
    before = screen_lines(h)
    for attempt in range(4):
        h.menu(title_x, item_y)
        h.wait(frames)
        if screen_lines(h) != before:
            if attempt:
                print("%s: %s took %d tries" % (ctx["label"], what, attempt + 1))
            return
    raise RuntimeError("%s: %s did not open" % (ctx["label"], what))


def act_reports(ctx):
    h, out = ctx["h"], []
    for name, x, y in REPORTS:
        menu_opens(ctx, x, y, 240, "report " + name)
        out.append(grab(ctx, "report-%s" % name))
        close_box(h, 3 if name in ("targetbook", "history") else 1)
    return out


def act_radio(ctx):
    h, gs = ctx["h"], ctx["gs"]
    sub_x = struct.unpack(">i", h.mem(gs + 0x476, 4))[0]
    waypoint = gs + 0x5C8 + 34                # the tender's (ship slot 0) waypoint_x[0]
    for attempt in range(4):
        h.menu(448, 31)                       # Special > Radio for help
        h.fast(3000)                          # the MAYDAY in Morse
        out = [grab(ctx, "radio")]
        for _ in range(3):
            h.type(" ")
            h.wait(120)
        h.park()
        # radio_for_help sends the tender to 1,800 west and north of the sub once the box is closed
        if struct.unpack(">i", h.mem(waypoint, 4))[0] == sub_x - 1800:
            return out
        print("%s: radio, try %d" % (ctx["label"], attempt + 2))
    raise RuntimeError("%s: Special > Radio for help did not reach the game" % ctx["label"])


TUBES = 0x1D6          # GameState: the tube panel's TubeSlot array, 0x26 bytes a slot (active, is_mine, ...)


def until(ctx, step, address, want, what):
    """Repeat a key or click until the byte at address reads want: one that arrives during a redraw can be
    lost, in either program."""
    for attempt in range(4):
        step()
        if ctx["h"].mem(address, 1)[0] == want:
            if attempt:
                print("%s: %s took %d tries" % (ctx["label"], what, attempt + 1))
            return
    raise RuntimeError("%s: %s did not reach the game" % (ctx["label"], what))


def act_mines(ctx, tubes="123"):
    """Map screen: tubes 1-3 to mines; back to the periscope; doors open; fire tubes 1-3 (time frozen, so all
    at one spot). Each step is checked in memory: the map mode, each tube's load, the bow doors, each tube."""
    h, gs = ctx["h"], ctx["gs"]
    map_mode = global_addr(ctx["label"], ctx["tbase"], "g_map_mode")
    key = lambda k, frames: lambda: (h.type(k), h.wait(frames))
    until(ctx, key("m", 200), map_mode, 1, "the map key")
    for k in tubes:
        until(ctx, lambda: h.click(49 + 37 * (int(k) - 1), 100, 120), gs + TUBES + 0x26 * int(k) + 1, 1,
              "the click on mine tube " + k)
    out = [grab(ctx, "mine-control")]
    until(ctx, key("p", 200), map_mode, 0, "the periscope key")
    until(ctx, key("\x1b", 120), gs + 0x1D1, 1, "the bow doors key")
    for k in tubes:
        until(ctx, key(k, 120), gs + TUBES + 0x26 * int(k), 1, "tube " + k)
    h.park()
    return out


def shifted(h, key):
    """Shift held round one key: the periscope's upper-case keys, and "<" (Shift+, on a US keyboard)."""
    scan = {"<": 0x33}.get(key) or SCAN[key.lower()]
    h.cmd("key 42 down")
    h.wait(5)
    h.cmd("key %d tap" % scan)
    h.wait(5)
    h.cmd("key 42 up")
    h.wait(150)


def periscope_key(ctx, key, up, direction):
    """Shift+key until the periscope bytes (GameState+0x40E: up, direction) read as wanted: a key that arrives
    while the view is being redrawn can be lost, in either program."""
    h, gs = ctx["h"], ctx["gs"]
    for _ in range(4):
        shifted(h, key)
        h.wait(300)                           # and let the view finish redrawing before a grab
        if tuple(h.mem(gs + 0x40E, 2)) == (up, direction):
            return
    raise RuntimeError("%s: Shift+%s did not reach the game" % (ctx["label"], key))


def act_periscope(ctx):
    """Periscope screen, periscope lowered and raised, then a look in each direction; the lock-step runs with
    it up, looking ahead."""
    h, out = ctx["h"], []
    h.type("p")
    h.wait(400)
    periscope_key(ctx, "K", 0, 0)             # lower (the start state has it up)
    out.append(grab(ctx, "periscope-lowered"))
    periscope_key(ctx, "K", 1, 0)             # and raise it again
    out.append(grab(ctx, "periscope-ahead"))
    for key, direction, name in (("L", 1, "starboard"), ("<", 2, "astern"), ("J", 3, "port")):
        periscope_key(ctx, key, 1, direction)
        out.append(grab(ctx, "periscope-%s" % name))
    periscope_key(ctx, "I", 1, 0)
    h.park()
    h.wait(200)
    return out


def act_screens(ctx):
    """Bridge view, periscope view, then the map screen with the sub and the tender plotted; the lock-step
    runs on the map screen."""
    h, out = ctx["h"], []
    view = global_addr(ctx["label"], ctx["tbase"], "g_periscope_mode")
    map_mode = global_addr(ctx["label"], ctx["tbase"], "g_map_mode")
    for key, name, address, want in (("c", "bridge", view, 0), ("p", "periscope", view, 1),
                                     ("m", "map", map_mode, 1)):
        until(ctx, lambda: (h.type(key), h.wait(200)), address, want, "the %s key" % name)
        out.append(grab(ctx, "screen-%s" % name))
    for key in "gs":                          # plot the sub, then the tender
        h.type(key)
        h.wait(120)
    out.append(grab(ctx, "screen-map-plotted"))
    h.park()
    return out


SETTINGS_X = 290
SUB_DIALOG = [(495, 45), (495, 61), (495, 77), (335, 93), (495, 109), (495, 125), (495, 141), (335, 157)]
SHIP_DIALOG = [(463, 45), (463, 61), (375, 93), (232, 109), (480, 125), (480, 157)]


def act_settings(ctx):
    """Settings: Level 7, Night time, Sound off, every Submarine Settings row changed, and Ship Settings
    with cruise speed 24, fast turns, other battle speeds, freighters and tankers aggressive."""
    h, out = ctx["h"], []
    status = global_addr(ctx["label"], ctx["tbase"], "g_status")
    menu_opens(ctx, SETTINGS_X, 15, 150, "Settings > Level")
    h.click(316, 112, 60)                     # 7
    out.append(grab(ctx, "settings-level"))
    h.click(276, 128, 120)                    # OK
    h.park()
    if h.mem(status + 0x22, 1)[0] != 7:
        raise RuntimeError("%s: the level is not 7 after the Level dialog" % ctx["label"])
    for item, offset, name in ((47, 0x1E, "Night time"), (23, 0x1D, "Sound")):
        before = h.mem(status + offset, 1)
        for _ in range(4):                    # a menu click can fall between two polls of the game loop
            h.menu(SETTINGS_X, item)
            h.wait(150)
            h.park()
            if h.mem(status + offset, 1) != before:
                break
        else:
            raise RuntimeError("%s: Settings > %s did not take" % (ctx["label"], name))
    for title, y, clicks, block, size in (("submarine", 63, SUB_DIALOG, "g_sub_settings", 11),
                                          ("ships", 71, SHIP_DIALOG, "g_ship_settings", 17)):
        address = global_addr(ctx["label"], ctx["tbase"], block)
        before = h.mem(address, size)
        menu_opens(ctx, SETTINGS_X, y, 200, "Settings > %s" % title)
        for x, cy in clicks:
            h.click(x, cy, 90)
        out.append(grab(ctx, "settings-%s" % title))
        h.click(272, 180, 120)                # OK
        if h.mem(address, size) == before:
            raise RuntimeError("%s: the %s settings did not change" % (ctx["label"], title))
    h.park()
    out.append(grab(ctx, "settings-night"))
    return out


def act_rapid(ctx):
    """Special > Rapid Sub (run with --time-scale 10). The item sets the time scale to 11 - scale at once (11,
    since it is 0 while frozen); a one-shot breakpoint on that write puts it back to 0 at the next instruction,
    until the resync sets 10.

    The breakpoint must not wait for a fixed point in the pass: the menu is handled by whichever of the many
    handle_event calls in a pass sees the click, and every sub_update left in that pass would move the sub
    at scale 11, so by a different amount in each run."""
    h, work = ctx["h"], ctx["work"]
    scale = global_addr(ctx["label"], ctx["tbase"], "g_status") + 0x21
    (work / "refreeze.txt").write_text("w b $%x 0\n" % scale)
    h.cmd("debug b ($%x).b = 11 :trace :quiet :once :file refreeze.txt" % scale)
    h.menu(448, 15)
    h.park()
    h.wait(100)
    if h.mem(scale - 0x21 + 0x1C, 1)[0] != 1 or h.mem(scale, 1)[0] != 0:
        raise RuntimeError("%s: Rapid Sub not set, or not frozen again: %s" % (ctx["label"], h.mem(scale - 0x21 + 0x1C, 6).hex()))
    return [grab(ctx, "rapid-sub")]


def click_until(ctx, x, y, offset, want, what):
    """Click until GameState+offset reads want: a click during a redraw can be lost, in either program."""
    h, gs = ctx["h"], ctx["gs"]
    for _ in range(4):
        h.click(x, y, 150)
        if h.mem(gs + offset, 1)[0] == want & 0xFF:
            return
    raise RuntimeError("%s: the click on %s did not reach the game" % (ctx["label"], what))


def act_panel(ctx):
    """The control panel by mouse: dive planes and rudder, throttle, power, doors, two tubes fired.

    Panel coordinates are panel_zones and the button rectangles (panel-local, the panel starts at y 140).
    Throttle GameState+0x410, planes +0x412, rudder +0x413, doors +0x1D0/+0x1D1, power +0x4A6."""
    h, gs = ctx["h"], ctx["gs"]
    click_until(ctx, 498, 156, 0x412, -1, "planes up")
    click_until(ctx, 470, 171, 0x413, -1, "rudder left")
    click_until(ctx, 498, 171, 0x413, 0, "helm centre")
    click_until(ctx, 528, 171, 0x413, 1, "rudder right")
    click_until(ctx, 498, 185, 0x412, 1, "planes down")
    click_until(ctx, 436, 172, 0x410, 1, "throttle notch 1")
    click_until(ctx, 436, 154, 0x410, 4, "throttle notch 4")
    out = [grab(ctx, "panel-helm")]
    click_until(ctx, 570, 184, 0x4A6, 1, "power off")
    click_until(ctx, 570, 190, 0x4A6, 2, "diesel")
    out.append(grab(ctx, "panel-diesel"))
    click_until(ctx, 570, 175, 0x4A6, 0, "battery")
    click_until(ctx, 310, 188, 0x1D1, 1, "bow doors")
    click_until(ctx, 310, 170, 0x1D0, 1, "stern doors")
    torpedoes = struct.unpack(">i", h.mem(gs + 0x1D2, 4))[0]
    click_until(ctx, 340, 183, 0x1D5, torpedoes - 1, "tube 1")
    click_until(ctx, 340, 165, 0x1D5, torpedoes - 2, "tube 7")
    out.append(grab(ctx, "panel-fired"))
    return out


CTRL = 0x1D


def ctrl_key(ctx, key):
    """Ctrl+key. The game reads the modifiers when it gets to the event, which can be more than a whole pass
    after the key, and without Ctrl the letter is a game command (E and R set the throttle, S plots the
    tender, L turns the periscope). So Ctrl stays down until a one-shot breakpoint shows that
    handle_ctrl_key has run. Returns False if it did not within about 1,000 frames (the key was lost)."""
    h = ctx["h"]
    entry = ctx["tbase"] + (0x1FB28 - 0x10000 if ctx["label"] == "original" else MAP["HANDLE_CTRL_KEY"])
    (ctx["work"] / "ctrlhit.txt").write_text("m $%x-$%x\n" % (entry, entry + 2))
    mark = len(h.log())
    h.cmd("debug b pc = $%x :trace :quiet :once :file ctrlhit.txt" % entry)
    h.cmd("key %d down" % CTRL)
    h.wait(5)
    h.cmd("key %d tap" % SCAN[key])
    hit = False
    for _ in range(50):
        h.wait(20)
        if re.search(r"(?mi)^%08x: " % entry, h.log()[mark:]):
            hit = True
            break
    h.cmd("key %d up" % CTRL)
    h.wait(30)
    return hit


def act_ctrlkeys(ctx):
    """Ctrl+S twice (sound off, on), Ctrl+E and Ctrl+R (reports), Ctrl+L (the Level dialog, OK)."""
    h = ctx["h"]
    sound = global_addr(ctx["label"], ctx["tbase"], "g_status") + 0x1D
    for want in (0, 1):
        for _ in range(4):
            ctrl_key(ctx, "s")
            if h.mem(sound, 1)[0] == want:
                break
        else:
            raise RuntimeError("%s: Ctrl+S did not reach the game" % ctx["label"])
    out = []
    base = (h.mem(0xFF8201, 1)[0] << 16) | (h.mem(0xFF8203, 1)[0] << 8)
    line = base + 100 * 160                   # a screen line through the report's box
    for key, name in (("e", "exec"), ("r", "radar")):
        h.wait(150)
        before = h.mem(line, 160)
        for _ in range(4):
            if ctrl_key(ctx, key):
                h.wait(120)
                if h.mem(line, 160) != before:
                    break
        else:
            raise RuntimeError("%s: Ctrl+%s did not open its report" % (ctx["label"], key.upper()))
        out.append(grab(ctx, "ctrl-%s" % name))
        close_box(h)
    for _ in range(4):
        if ctrl_key(ctx, "l"):
            break
    else:
        raise RuntimeError("%s: Ctrl+L did not reach the game" % ctx["label"])
    h.wait(120)
    out.append(grab(ctx, "ctrl-level"))
    h.click(276, 128, 120)                    # OK
    h.park()
    return out


def menu_with_clock(ctx, title_x, item_y, clock_value):
    """A menu command, with TickCount's clock and the XBIOS seed set while the menu is down (the game waits
    in the menu): New Mission picks its mission from TickCount and its ships with Random, and the two
    programs reach the menu with different clocks, after different numbers of frozen passes."""
    h, b = ctx["h"], BUILDS[ctx["label"]]
    clock = ctx["tbase"] + b["tickcount"] + 14
    h.cmd("mouse abs %d 5" % title_x)
    h.wait(150)
    h.cmd("mouse rel 5 %d" % (item_y // 2))
    h.wait(10)
    h.cmd("mouse rel 0 %d" % (item_y - 5 - item_y // 2))
    h.wait(30)
    h.cmd("debug w l $%x $%x" % (clock, clock_value))
    h.cmd("debug w l $%x $%x" % (SEED_ADDR, SEED))
    h.cmd("button left click")


def act_mission(ctx):
    """Mission > New Mission (mission 1, a 45-hour mine mission), its orders and loadout; View Current;
    Reports > TimeLeft; Extra Missions; Desk > About; File > Quit, cancelled."""
    h, gs = ctx["h"], ctx["gs"]
    # A little ahead of where the frozen passes have taken the clock (mission_clock adds the ticks since the
    # last pass, so a big jump would expire the mission), and 98309 % 15 == 14: mission 2 at the second call.
    menu_with_clock(ctx, 370, 15, 98309)
    h.fast(6000)                              # the orders in Morse
    h.type(" ")
    h.wait(200)
    out = [grab(ctx, "mission-new")]
    menu_opens(ctx, 370, 23, 60, "Mission > View Current")
    h.fast(3000)
    h.type(" ")
    h.wait(200)
    menu_opens(ctx, 200, 39, 240, "Reports > TimeLeft")
    out.append(grab(ctx, "mission-timeleft"))
    close_box(h)
    menu_opens(ctx, 370, 39, 240, "Mission > Extra Missions")
    out.append(grab(ctx, "mission-extra"))
    h.click(240, 144, 240)                    # OK: without the additional missions disk, nothing happens
    h.park()
    menu_opens(ctx, 40, 15, 240, "Desk > About")
    out.append(grab(ctx, "mission-about"))
    h.click(316, 140, 120)                    # OK
    h.park()
    menu_opens(ctx, 90, 79, 240, "File > Quit")
    out.append(grab(ctx, "mission-quit"))
    h.click(358, 112, 120)                    # Cancel
    h.park()
    return out


MISSION_HEADER = 0x4BC                       # GameState: (gs->sub).mission, the 264-byte header from M
MISSION_CLOCK_OFFSET = 2                     # TickCount's value in New Mission, less the clock written


def act_newmission(ctx):
    """Mission > New Mission at level 6 or more, which picks one of all 20 missions with TickCount() % 20 + 1:
    the clock is set for --mission, and the header in GameState checked against that record of M.

    The last key (the space that closes the orders, or a mine mission's loadout OK) is left to run(), which
    presses it once the resync breakpoint is armed: the first pass of the new mission is then the resync in
    both programs. Otherwise a frame count decides how many passes run with time frozen before it, and the
    rebuild, which is faster, runs more. In mission 17 that showed: ship 1 starts on its first waypoint and
    its next_waypoint flips between 1 and 2 every pass until it moves, so the two programs met it one flip
    apart."""
    h, gs, n = ctx["h"], ctx["gs"], ctx["args"].mission
    if h.mem(global_addr(ctx["label"], ctx["tbase"], "g_status") + 0x22, 1)[0] < 6:
        raise RuntimeError("--action newmission needs level 6 or more (--set g_status+0x22:b=6)")
    # Ahead of the frozen passes' clock, as in act_mission: 100000 % 20 == 0.
    menu_with_clock(ctx, 370, 15, 100000 + (n - 1 - MISSION_CLOCK_OFFSET) % 20)
    h.fast(6000)                              # the orders in Morse
    missions = (ROOT / "extracted" / "GATO" / "M").read_bytes()
    record = missions[(n - 1) * 2200:(n - 1) * 2200 + 264]
    got = h.mem(gs + MISSION_HEADER, 264)
    if got[:256] != record[:256]:
        found = [k + 1 for k in range(20) if missions[k * 2200:k * 2200 + 256] == got[:256]]
        raise RuntimeError("%s: New Mission loaded mission %s, not %d" % (ctx["label"], found or "?", n))
    out = [grab(ctx, "newmission-%d" % n)]
    if record[258] == 3:                      # a mine mission: the loadout dialog comes after the orders
        h.type(" ")
        h.wait(200)
        h.park()
        ctx["last_step"] = lambda: (h.click(267, 128, 2), h.park())
    else:
        ctx["last_step"] = lambda: h.type(" ")
    return out


ACTIONS = {"save": act_save, "load": act_load, "reports": act_reports, "radio": act_radio, "mines": act_mines,
           "periscope": act_periscope, "screens": act_screens, "settings": act_settings, "rapid": act_rapid,
           "panel": act_panel, "ctrlkeys": act_ctrlkeys, "mission": act_mission,
           "newmission": act_newmission}


def place(edits: list, x: int, y: int, heading: int, depth: int) -> None:
    edits += ["GameState+0x476:l=%d" % x, "GameState+0x47A:l=%d" % y, "GameState+0x482:w=%d" % (x // 10),
              "GameState+0x484:w=%d" % (y // 10), "GameState+0x3F0:l=%d" % heading,
              "GameState+0x3A4:l=%d" % depth]


def scenario_edits(work: Path, args) -> list:
    """Placements read from the start state: next to an island's shoal, at the home quadrant, at the tender."""
    gs = (work / "GameState.bin").read_bytes()
    edits: list = []
    if args.scenario == "rescue":                 # head west onto a shoal of the target quadrant
        sys.path.insert(0, str(ROOT / "tools"))
        from hatari_play import Terrain, find_spot   # noqa: E402
        x, y, heading = find_spot(Terrain(), gs[0x4BC + 0x104], "shoal")
        place(edits, x, y, heading, 0)
        edits += ["GameState+0x4A6:b=2", "GameState+0x410:b=2", "GameState+0x413:b=0"]   # diesels, throttle 2
    elif args.scenario == "complete":             # rescue done; cross into quadrant 7 heading west
        place(edits, 102500, 125000, 27000, 0)
        edits += ["g_progress+0x18:b=1", "GameState+0x4A6:b=2", "GameState+0x410:b=4", "GameState+0x413:b=0"]
    elif args.scenario == "resupply":             # 900 east of the tender, 90 deg off its course, low on all
        tx, ty = struct.unpack(">ii", gs[0x5C8 + 202:0x5C8 + 210])
        course = s32(gs[0x5C8 + 218:0x5C8 + 222])
        place(edits, tx + 9000, ty, (course + 9000) % 36000, 0)
        edits += ["GameState+0x446:l=100000", "GameState+0x426:l=300000", "GameState+0x1D2:l=5",
                  "g_status+0x28:b=1", "g_status+0x2F:b=1", "g_condition+0:l=13",
                  "GameState+0x410:b=0", "GameState+0x413:b=0"]
    elif args.scenario == "minefield":            # 40 ft, engine off, in open water on a live ship's course
        import math
        sys.path.insert(0, str(ROOT / "tools"))
        from hatari_play import Terrain       # noqa: E402
        t = Terrain()
        found = None
        for k in [args.ship] + [n for n in range(1, 9) if n != args.ship]:
            ship = 0x5C8 + 242 * k
            if not 0 < gs[ship + 31] < 128:
                continue
            sx, sy = struct.unpack(">ii", gs[ship + 202:ship + 210])
            c = math.radians(s32(gs[ship + 218:ship + 222]) / 100.0)
            for d in range(24000, 4000, -2000):
                x, y = int(sx + d * math.sin(c)), int(sy + d * math.cos(c))
                if 0 < x < 250000 and 0 < y < 200000 and all(
                        t.kind(x + dx, y + dy) == "water" for dx in (-2500, 0, 2500) for dy in (-2500, 0, 2500)):
                    found = (k, d, x, y)
                    break
            if found:
                break
        if not found:
            raise SystemExit("minefield: no open water ahead of any ship")
        k, d, x, y = found
        print("minefield: sub at (%d, %d), %d ahead of ship %d" % (x, y, d, k))
        place(edits, x, y, 0, 4000)
        edits += ["GameState+0x4A6:b=1", "GameState+0x410:b=0", "GameState+0x413:b=0"]
    elif args.scenario == "plume":                # with --start torp: a ship just ahead of torpedo 1
        # The sub goes 2,000 behind torpedo 2 (heading north, surfaced, periscope up and ahead), and the
        # ship, at 127 hit points, 30 past torpedo 1 and heading north too (inside the 50-unit hit radius
        # for that angle): a torpedo takes at most (9 - level) * (7 - hull hardness) + 51 = 114, so the hit
        # damages it without sinking it, about 2,700 from the sub and in the periscope's view. A damaged
        # ship's water plume is the only path to InsetRect.
        t1, t2 = 0x1D6 + 0x26, 0x1D6 + 0x26 * 2
        if not (gs[t1] and gs[t2]):
            raise SystemExit("plume: needs --start torp, with tubes 1 and 2 running")
        x1, y1 = struct.unpack(">ii", gs[t1 + 18:t1 + 26])
        x2, y2 = struct.unpack(">ii", gs[t2 + 18:t2 + 26])
        place(edits, x2, y2 + 2000, 0, 0)
        ship = 0x5C8 + 242 * args.ship
        edits += ["GameState+%#x:b=127" % (ship + 31),
                  "GameState+%#x:l=%d" % (ship + 202, x1), "GameState+%#x:l=%d" % (ship + 206, y1 - 30),
                  "GameState+%#x:w=%d" % (ship + 222, x1 // 10), "GameState+%#x:w=%d" % (ship + 224, (y1 - 30) // 10),
                  "GameState+%#x:l=0" % (ship + 218)]
    elif args.scenario == "approach":             # 30 ft, every ship out of earshot, heading for the nearest
        import math
        sys.path.insert(0, str(ROOT / "tools"))
        from hatari_play import Terrain       # noqa: E402
        t = Terrain()
        ships = [struct.unpack(">ii", gs[0x5C8 + 242 * k + 202:0x5C8 + 242 * k + 210])
                 for k in range(1, 9) if 0 < gs[0x5C8 + 242 * k + 31] < 128]
        best, low = None, args.near or 26000      # out of earshot at level 0; further for higher levels
        for x in range(10000, 250000, 2500):
            for y in range(10000, 200000, 2500):
                near = min(ships, key=lambda p: math.hypot(p[0] - x, p[1] - y))
                d = math.hypot(near[0] - x, near[1] - y)
                if low <= d <= low + 6000 and all(t.kind(x + dx, y + dy) == "water"
                                               for dx in (-3000, 0, 3000) for dy in (-3000, 0, 3000)):
                    if best is None or d < best[0]:
                        best = (d, x, y, near)
        if not best:
            raise SystemExit("approach: no spot found")
        d, x, y, (sx, sy) = best
        heading = int(math.degrees(math.atan2(sx - x, y - sy)) * 100) % 36000   # map Y grows southwards
        print("approach: sub at (%d, %d), %d from the nearest ship, heading %d" % (x, y, d, heading))
        place(edits, x, y, heading, 3000)
        edits += ["GameState+0x413:b=0"]
    elif args.scenario == "charges":              # a destroyer about to pass over a quiet sub it knows about
        x, y = 120000, 160000                     # quadrant 3, open water
        ship = 0x5C8 + 242 * args.ship
        place(edits, x, y, 0, 4500 + 1300)        # 13 ft below the last known depth
        edits += ["GameState+0x4A6:b=1", "GameState+0x410:b=0", "GameState+0x413:b=0", "GameState+0x3CA:l=0",
                  "GameState+%#x:b=1" % (ship + 232), "GameState+%#x:b=40" % (ship + 31),
                  "GameState+%#x:l=%d" % (ship + 202, x + 3000), "GameState+%#x:l=%d" % (ship + 206, y),
                  "GameState+%#x:w=%d" % (ship + 222, (x + 3000) // 10), "GameState+%#x:w=%d" % (ship + 224, y // 10),
                  "GameState+%#x:l=27000" % (ship + 218),
                  "g_status+0x4:l=18000", "g_status+0x8:l=0", "g_status+0xC:l=%d" % (x // 10),
                  "g_status+0x10:l=%d" % (y // 10), "g_status+0x14:l=4500"]
    elif args.scenario == "oxygen":               # 50 ft, power off, almost out of oxygen
        x, y = struct.unpack(">ii", gs[0x476:0x47E])
        place(edits, x, y, s32(gs[0x3F0:0x3F4]), 5000)
        edits += ["GameState+0x4A6:b=1", "GameState+0x410:b=0", "GameState+0x413:b=0", "GameState+0x466:l=1501"]
    elif args.scenario == "timeout":              # 300 frames before the mission's time limit
        hours = gs[0x5BC + 5]
        if hours < 15:
            raise SystemExit("timeout: the start mission has no time limit")
        edits += ["g_progress+0:l=%d" % (hours * 3600 - 300)]
    elif args.scenario == "land":                 # surfaced on the diesels, heading west onto the target island
        sys.path.insert(0, str(ROOT / "tools"))
        from hatari_play import Terrain, find_spot   # noqa: E402
        x, y, heading = find_spot(Terrain(), gs[0x4BC + 0x104], "land")
        place(edits, x, y, heading, 0)
        edits += ["GameState+0x4A6:b=2", "GameState+0x410:b=4", "GameState+0x413:b=0"]
    return edits


def screen_diff(a: bytes, b: bytes) -> tuple[int, tuple | None]:
    """Differing pixels outside the clock dial and the parked pointer, and their bounding box in ST pixels."""
    n, box = 0, None
    for off in range(0, min(len(a), len(b)), 4):
        if a[off:off + 4] == b[off:off + 4]:
            continue
        y, word = off // 160, (off % 160) // 4
        for bit in range(16):
            x = word * 16 + bit
            pa = ((a[off] << 8 | a[off + 1]) >> (15 - bit) & 1) | (((a[off + 2] << 8 | a[off + 3]) >> (15 - bit) & 1) << 1)
            pb = ((b[off] << 8 | b[off + 1]) >> (15 - bit) & 1) | (((b[off + 2] << 8 | b[off + 3]) >> (15 - bit) & 1) << 1)
            if pa != pb and not any(x0 <= x <= x1 and y0 <= y <= y1 for x0, y0, x1, y1 in MASKED):
                n += 1
                box = (min(box[0], x), min(box[1], y), max(box[2], x), max(box[3], y)) if box else (x, y, x, y)
    return n, box


def compare_action(action: str) -> bool:
    a, b = ACTION_RESULTS.get("original"), ACTION_RESULTS.get("rebuilt")
    if not (a and b):
        print("action %s: missing results" % action)
        return False
    same = True
    for name in a["snapshot"]:
        x, y = bytearray(a["snapshot"][name]), bytearray(b["snapshot"][name])
        for off, size in FREE_RUNNING.get(name, []) + ACTION_MASKS.get(action, {}).get(name, []):
            x[off:off + size] = y[off:off + size] = bytes(size)
        offs = [k for k in range(len(x)) if x[k] != y[k]]
        if offs:
            same = False
            print("  after %s: %s differs at %s" % (action, name, ", ".join("+0x%03x" % k for k in offs[:16])))
            print("    original %s" % " ".join("%02x" % x[k] for k in offs[:16]))
            print("    rebuilt  %s" % " ".join("%02x" % y[k] for k in offs[:16]))
    for pa, pb in zip(a["artifacts"], b["artifacts"]):
        da, db = pa.read_bytes(), pb.read_bytes()
        if pa.suffix == ".scr":
            n, box = screen_diff(da, db)
            print("  screen %-22s %s" % (pa.stem, "identical" if not n else "%d pixels differ in %s" % (n, box)))
            same &= n == 0
        else:                             # a saved game: mask the counters that run while frozen
            da, db = bytearray(da), bytearray(db)
            offset = 0
            for name, size in BLOCKS:
                for off, n in FREE_RUNNING.get(name, []):
                    da[offset + off:offset + off + n] = db[offset + off:offset + off + n] = bytes(n)
                offset += size
            offs = [k for k in range(min(len(da), len(db))) if da[k] != db[k]]
            print("  file %-24s %s" % (pa.name, "identical (%d bytes, free-running counters masked)" % len(da)
                                        if da == db else "DIFFERS at %s" % ["0x%x" % k for k in offs[:16]]))
            same &= da == db
    print("action %s: %s" % (action, "IDENTICAL snapshot, files and screens" if same else "DIFFERENCES"))
    return same


def check_resource_address() -> None:
    """GATORSC.RSC sits right above the program's memory, and Settings > Ships > OK reads its address as an
    object number (src/globals.c, _MNEED): it has to be where the original's is. Both RAM dumps (from $10000,
    taken by find_game_state) are searched for the file's header."""
    header = (ROOT / "extracted" / "GATO" / "GATORSC.RSC").read_bytes()[:36]
    at = {}
    for label in ("original", "rebuilt"):
        i = (OUT / label / "ram.bin").read_bytes().find(header)
        at[label] = 0x10000 + i if i >= 0 else None
    if at["original"] == at["rebuilt"]:
        print("resource at $%x in both" % at["original"])
    else:
        print("RESOURCE MOVED: original $%x, rebuilt $%x: adjust _MNEED in src/globals.c by %+d"
              % (at["original"], at["rebuilt"], at["original"] - at["rebuilt"]))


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
    p.add_argument("--near", type=int, help="put the sub this far east of a ship (map units); with --scenario "
                                           "approach, the least distance to any ship (default 26000)")
    p.add_argument("--action", choices=sorted(ACTIONS), help="UI steps run with time frozen, then lock-step")
    p.add_argument("--scenario", choices=["rescue", "complete", "resupply", "minefield", "plume", "approach", "charges",
                                          "oxygen", "timeout", "land"])
    p.add_argument("--answers", help="how to answer stalls, in order: ret or X:Y (a click), comma-separated")
    p.add_argument("--time-scale", type=int, help="after an action: 1, or 10 for Rapid Sub (default: start's)")
    p.add_argument("--max-alerts", type=int, default=20)
    p.add_argument("--mission", type=int, default=1, choices=range(1, 21), metavar="1-20",
                   help="with --action newmission: the mission New Mission is to pick")
    p.add_argument("--ship", type=int, default=1, help="ship slot for --near")
    p.add_argument("--coverage", metavar="NAME", help="also record which of the rebuild's functions ran, "
                                                      "in coverage/NAME.txt")
    args = p.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    start = OUT / args.start
    if not (args.reuse_start and (start / "GameState.bin").exists()):
        start = make_start_state(args)
    a = run("original", start, args)
    b = run("rebuilt", start, args)
    check_resource_address()
    if args.action:
        compare_action(args.action)
    compare(a, b, args.limit)


if __name__ == "__main__":
    main()
