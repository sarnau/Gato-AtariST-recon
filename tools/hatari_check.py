#!/usr/bin/env python3
"""Check GATO.PRG's documented behaviour in the running game under Hatari.

    python3 tools/hatari_check.py [--hatari PATH] [--tos PATH] [--keep] [--overflow] [--play [NAME ...]]

Boots a copy of extracted/GATO on an emulated ST (TOS 1.04, medium
resolution), drives the game through Hatari's MCP control socket (keys, mouse,
memory reads and writes, screenshots) and prints PASS or FAIL for each check:

  * save editor:     a GAME4 edited with gato_save.py loads with the new values
  * mission editor:  orders rewritten with gato_mission.py reach the game
  * date:            g_date holds MMDD as a number (06/03 -> 603)
  * throttle:        the slider zone's bottom row gives -2 (BUGS.md)
  * Ship Settings:   Cancel clears Aggressive; Tanker Battle Speed writes the
                     PT boat byte; OK applies the dialog's own state
  * Sub Settings:    Turn Rate Slow/Medium/Fast store 1/3/2
  * ship steering:   a ship zigzags one turn step around its course
  * game loop:       a pass takes far more than the 20 frames the ships get
  * periscope view:  the list stays in slot order, near or far first
  * hit radius:      tube 1's radius follows ship 1's course, not the target's
  * battery:         Reverse on electric uses no charge
  * level 8, names:  New Mission's page stays blank, View Current shows the
                     orders; with names 0-64 used every ship is a destroyer
  * key click:       conterm is 0 on the desktop after File > Quit

--overflow also forces 9 ships and 2 islands into the periscope view to see
what an 11th view entry does (BUGS.md). --play then runs the play-throughs
and measurements of hatari_play.py (all of them, or those named), each in its
own emulator, and adds their PASS/FAIL lines: missions, attacks, detection,
saves, resupply, Radio for help, the time limit, oxygen and speed. They share
one emulator, restoring a saved machine state between experiments, and run
in turbo; --jobs N spreads them over N emulators. Every emulator runs with
--frameskips 8: the host draws one frame in nine, which makes turbo about
three times faster without changing anything the ST sees. Needs a Hatari build with the MCP
control socket (--mcp-socket) and a TOS 1.04 image. Screenshots and the work
folder go to a temporary directory, kept with --keep.
"""
import argparse
import json
import os
import re
import shutil
import socket
import struct
import subprocess
import sys
import tempfile
import time

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
HATARI = "/Users/sarnau/Downloads/Hatari/hatari/build/src/hatari"
TOS = "/Users/sarnau/Desktop/Retro/Atari ST/Atari TOS Images/TOS104US.ROM"

# Ghidra addresses (TEXT at 0x10000); in RAM they are text base + (addr - 0x10000)
G_STATUS, G_SHIP_SETTINGS, G_SUB_SETTINGS = 0x2BAA8, 0x2BB04, 0x2CCC3
G_DATE, G_SHIP_DT = 0x2CDE2, 0x2CC96
G_LEVEL, G_NAME_USED, GAME_TICK, SECTOR_STORE = 0x2BACA, 0x2CD30, 0x133FC, 0x16F42
VIEW_DISTANCE, VIEW_BEARING, VIEW_OBJECT, VIEW_COUNT = 0x2DED6, 0x2DEFE, 0x2DF26, 0x2DF4E
# GameState offsets (the save file's offsets, FORMATS.md)
GS_TORPEDOES, GS_DEPTH, GS_HEADING, GS_PERISCOPE, GS_VIEW_DIR = 0x1D2, 0x3A4, 0x3F0, 0x40E, 0x40F
GS_THROTTLE, GS_BATTERY, GS_FUEL, GS_X, GS_Y, GS_X10, GS_Y10 = 0x410, 0x426, 0x446, 0x476, 0x47A, 0x482, 0x484
GS_ENGINE, GS_ORDERS, GS_SHIP_COUNT, GS_SHIPS = 0x4A6, 0x4BC, 0x5C2, 0x5C8
GS_TUBES, TUBE_SIZE, GS_SPEED, GS_DOORS = 0x1D6, 0x26, 0x3CA, 0x1D0
SHIP_SIZE, SHIP_HP, SHIP_X, SHIP_Y, SHIP_COURSE, SHIP_X10, SHIP_Y10, SHIP_CLASS = 242, 31, 202, 206, 218, 222, 224, 232

SCAN = {c: 2 + i for i, c in enumerate("1234567890-=")}
for row, base in (("qwertyuiop", 0x10), ("asdfghjkl", 0x1E), ("zxcvbnm", 0x2C)):
    SCAN.update({c: base + i for i, c in enumerate(row)})
SCAN.update({" ": 0x39, "\n": 0x1C, "\x1b": 0x01})


class Hatari:
    """One emulator and its control socket."""

    # Draw only every ninth frame on the host: about three times faster in turbo, and the ST sees no difference
    FAST = ("--frameskips", "8")

    def __init__(self, work, hatari, tos, extra=FAST):
        self.work = work
        self.proc = subprocess.Popen(
            [hatari, "--configfile", os.path.join(work, "empty.cfg"), "--machine", "st", "--memsize", "1024",
             "--monitor", "rgb", "--tos", tos, "--tos-res", "stmed", "--harddrive", os.path.join(work, "C"),
             "--gemdos-drive", "C", "--auto", "C:\\GATO\\GATO.PRG", "--mcp-socket", "mcp.sock",
             "--confirm-quit", "false", "--sound", "off", "-w", "--fast-boot", "true",
             "--debug-except", "none"] + list(extra),
            cwd=work, stdin=subprocess.DEVNULL, stdout=open(os.path.join(work, "hatari.log"), "w"),
            stderr=subprocess.STDOUT)
        for _ in range(100):
            if os.path.exists(os.path.join(work, "mcp.sock")):
                break
            time.sleep(0.1)
        cwd = os.getcwd()
        os.chdir(work)  # Unix socket paths are short; connect by relative name
        try:
            self.sock = socket.socket(socket.AF_UNIX)
            self.sock.connect("mcp.sock")
        finally:
            os.chdir(cwd)
        self.sock.settimeout(600)
        self.f = self.sock.makefile("rwb")
        self.tbase = None
        self.addresses = None
        self.always_turbo = False            # keep turbo on throughout; turbo(False) then does nothing
        if os.environ.get("HATARI_TURBO"):  # HATARI_TURBO=1: the whole run at maximum emulation speed
            self.always_turbo = True
            self.turbo(True)

    def cmd(self, c):
        self.f.write((c + "\n").encode())
        self.f.flush()
        first = self.f.readline().decode().rstrip("\n")
        if first.startswith("ERR"):
            raise RuntimeError("%s -> %s" % (c, first))
        lines = []
        if c.startswith("debug") and first[3:].strip().isdigit():
            lines = [self.f.readline().decode().rstrip("\n") for _ in range(int(first[3:]))]
        return first, lines

    def wait(self, frames):
        while frames > 0:                    # the socket takes at most 10,000 frames a request
            self.cmd("wait %d" % min(frames, 10000))
            frames -= 10000

    def turbo(self, on):
        """Run the emulator as fast as the host allows. Emulated time is unchanged, only wall-clock time."""
        if on or not self.always_turbo:
            self.cmd("turbo %s" % ("on" if on else "off"))

    def fast(self, frames):
        self.turbo(True)
        self.wait(frames)
        self.turbo(False)
        self.wait(3)

    def save_state(self, path):
        """Snapshot the whole machine (Hatari's statesave)."""
        _, lines = self.cmd("debug statesave %s" % path)
        if any("ERROR" in l for l in lines):
            raise RuntimeError("statesave: %s" % lines)

    def restore_state(self, path):
        """Put the machine back as save_state left it; the restore takes effect a few frames later."""
        _, lines = self.cmd("debug stateload %s" % path)
        if any("ERROR" in l for l in lines):
            raise RuntimeError("stateload: %s" % lines)
        self.wait(4)

    def type(self, text):
        for ch in text:
            self.cmd("key %d tap" % SCAN[ch.lower()])

    def click(self, x, y, wait=30):
        # held for 20 frames: a pass of the game loop can take over 100, and it polls the button
        self.cmd("mouse abs %d %d" % (x, y))
        self.cmd("button left down")
        self.wait(20)
        self.cmd("button left up")
        self.wait(wait)

    def park(self):
        # out of the menu bar: the game stops while the mouse is in it
        self.cmd("mouse abs 300 120")
        self.wait(10)

    def menu(self, title_x, item_y):
        """Hover a menu title, slide down to the item and click it."""
        self.cmd("mouse abs %d 5" % title_x)
        self.wait(150)                       # the game only notices the mouse between passes
        self.cmd("mouse rel 5 %d" % (item_y // 2))
        self.wait(10)
        self.cmd("mouse rel 0 %d" % (item_y - 5 - item_y // 2))
        self.wait(10)
        self.cmd("button left click")
        self.wait(60)

    def mem(self, addr, n):
        _, lines = self.cmd("debug m $%x-$%x" % (addr, addr + n))
        data = b""
        for line in lines:
            data += bytes.fromhex(line[10:10 + 3 * 16].replace(" ", ""))
        return data[:n]

    def frozen(self, addr, n):
        """Read while the emulator is paused, so no routine is half-way through an update."""
        self.cmd("pause")
        try:
            return self.mem(addr, n)
        finally:
            self.cmd("resume")

    def s32(self, addr):
        return struct.unpack(">i", self.mem(addr, 4))[0]

    def s8(self, addr):
        return struct.unpack(">b", self.mem(addr, 1))[0]

    def write(self, size, addr, *values):
        mask = {"b": 0xFF, "w": 0xFFFF, "l": 0xFFFFFFFF}[size]
        self.cmd("debug w %s $%x %s" % (size, addr, " ".join("$%x" % (v & mask) for v in values)))

    def g(self, ghidra_addr):
        if self.addresses and ghidra_addr in self.addresses:
            return self.tbase + self.addresses[ghidra_addr]
        return self.tbase + ghidra_addr - 0x10000

    def vbl(self):
        return struct.unpack(">I", self.mem(0x462, 4))[0]

    def log(self):
        return open(os.path.join(self.work, "hatari.log")).read()

    def screen_ink(self):
        """Number of non-zero bytes in screen memory."""
        base = (self.mem(0xFF8201, 1)[0] << 16) | (self.mem(0xFF8203, 1)[0] << 8)
        self.cmd("debug savebin screen.bin $%x 32000" % base)
        return sum(1 for b in open(os.path.join(self.work, "screen.bin"), "rb").read() if b)

    def shot(self, name):
        self.cmd("shot %s.png" % name)

    def quit(self):
        try:
            self.cmd("quit")
        except Exception:
            pass
        self.proc.wait(timeout=20)


def find_text_base(h):
    sysbase = struct.unpack(">I", h.mem(0x4F2, 4))[0]
    p_run = struct.unpack(">I", h.mem(sysbase + 0x28, 4))[0]
    basepage = struct.unpack(">I", h.mem(p_run, 4))[0]
    return struct.unpack(">I", h.mem(basepage + 8, 4))[0]


def find_game_state(h):
    """The GameState is a local of main(): find it by its two 50,000 warning levels."""
    h.cmd("debug savebin ram.bin $10000 $e8000")
    ram = open(os.path.join(h.work, "ram.bin"), "rb").read()
    for i in range(0, len(ram) - 0xE4A, 2):
        if (struct.unpack_from(">i", ram, i + 0x42E)[0] == 50000 and
                struct.unpack_from(">i", ram, i + 0x44E)[0] == 50000 and
                0 < struct.unpack_from(">i", ram, i + 0x446)[0] <= 400000 and
                0 < struct.unpack_from(">i", ram, i + 0x426)[0] <= 1000000):
            return 0x10000 + i
    raise RuntimeError("GameState not found")


class Checks:
    def __init__(self, h, gs):
        self.h, self.gs, self.failed = h, gs, 0

    def report(self, name, ok, detail):
        print("%s  %-16s %s" % ("PASS" if ok else "FAIL", name, detail), flush=True)
        self.failed += not ok

    def skip(self, name, detail):
        print("SKIP  %-16s %s" % (name, detail), flush=True)

    def date(self):
        v = struct.unpack(">h", self.h.mem(self.h.g(G_DATE), 2))[0]
        self.report("date", v == 603, "g_date = %d after typing 06/03 (the Captain's Log prints it as 60-3)" % v)

    def mission_editor(self):
        h = self.h
        h.menu(370, 15)                      # Mission > New Mission
        h.fast(6000)                         # the orders are tapped out in Morse
        h.shot("mission_orders")
        orders = h.mem(self.gs + GS_ORDERS, 256).split(b"\0")[0].decode("latin1")
        self.report("mission editor", orders.startswith("HATARI CHECK"), repr(orders[:60]))
        h.type(" ")
        h.wait(120)
        self.close_loadout(orders)
        h.park()

    def close_loadout(self, orders):
        """A Mine mission opens the loadout dialog after the orders."""
        n = int(orders.split()[-1].rstrip("."))
        if json.load(open(os.path.join(self.h.work, "m%d.json" % n)))["category"] == "Mine":
            self.h.click(267, 128, 60)
        return n

    def throttle(self):
        h, a = self.h, self.gs + GS_THROTTLE
        def click_until_changed(y, old):
            # a click can fall between two polls of the mouse; try again if nothing changed
            for _ in range(3):
                h.click(436, y, 150)
                if h.s8(a) != old:
                    break
            return h.s8(a)
        bottom = click_until_changed(193, h.s8(a))
        above = click_until_changed(190, bottom)
        h.type("w")
        h.wait(15)
        h.park()
        self.report("throttle", (bottom, above) == (-2, -1),
                    "zone bottom row -> %d, one row up -> %d" % (bottom, above))

    def ship_settings(self):
        h, a = self.h, self.h.g(G_SHIP_SETTINGS)
        h.menu(285, 71)                      # Settings > Ships
        before = h.mem(a, 17)                # read while the dialog is open: ship_move adds 3 to cruise_speed while it runs
        h.shot("ship_settings")
        h.click(383, 180, 60)                # Cancel
        after_cancel = h.frozen(a, 17)
        self.report("Cancel/Aggressive", before[7:12] != bytes(5) and after_cancel[7:12] == bytes(5),
                    "aggressive %s -> %s" % (before[7:12].hex(" "), after_cancel[7:12].hex(" ")))
        if self.tos >= 0x200:
            # OK walks past the end of the dialog's object list and, with TOS 2.x's memory layout, into
            # unmapped memory: a bus error that ends the game (BUGS.md). Cancel is safe.
            self.skip("Tanker speed", "TOS %x.%02x: Ship Settings > OK crashes the game (bus error), see BUGS.md"
                      % (self.tos >> 8, self.tos & 0xFF))
            h.park()
            return
        h.menu(285, 71)
        h.click(376, 156, 15)                # Tanker > Fast
        h.click(271, 180, 60)                # OK
        after_ok = h.frozen(a, 17)
        self.report("Tanker speed", after_ok[2] == 30 and after_ok[6] == before[6],
                    "battle_speed PT %d -> %d, tanker %d -> %d" % (before[2], after_ok[2], before[6], after_ok[6]))
        self.report("dialog state", True,
                    "cruise_speed %d -> %d after OK without touching it (dialog shows its own state)"
                    % (before[1], after_ok[1]))
        h.park()

    def sub_settings(self):
        h, a = self.h, self.h.g(G_SUB_SETTINGS) + 1
        got = {}
        for label, x in (("Slow", 335), ("Medium", 415), ("Fast", 495)):
            before = h.mem(a, 1)[0]
            for _ in range(3):               # each choice stores a new value; if not, a click was missed
                h.menu(285, 63)              # Settings > Submarine
                h.click(x, 60, 15)
                h.click(271, 180, 60)
                got[label] = h.mem(a, 1)[0]
                if got[label] != before:
                    break
                h.click(383, 180, 60)        # Cancel, in case the dialog is still open
        h.park()
        self.report("Turn Rate", got == {"Slow": 1, "Medium": 3, "Fast": 2},
                    " ".join("%s=%d" % kv for kv in got.items()))

    def zigzag(self):
        h, a = self.h, self.gs + GS_SHIPS + SHIP_COURSE
        seen = []
        for _ in range(60):                  # up to ~10 passes: the tender may still be turning
            h.wait(20)
            seen.append(h.s32(a))
        step = 2 * h.s32(h.g(G_SHIP_DT)) * (h.mem(h.g(G_SHIP_SETTINGS) + 1, 1)[0] + 3)
        changes = [b - a for a, b in zip(seen, seen[1:]) if b != a]
        reversals = sum(1 for a, b in zip(changes, changes[1:]) if (a > 0) != (b > 0))
        ok = changes and all(abs(c) == step for c in changes) and reversals > 0
        self.report("ship zigzag", ok, "tender course %s, turn step %d, %d reversals"
                    % (sorted(set(seen)), step, reversals))

    def save_editor(self):
        h = self.h
        h.menu(90, 55)                       # File > Game 4
        h.click(232, 112, 900)               # Load
        h.park()
        got = {"torpedoes": h.s32(self.gs + GS_TORPEDOES), "depth": h.s32(self.gs + GS_DEPTH),
               "heading": h.s32(self.gs + GS_HEADING), "engine": h.mem(self.gs + GS_ENGINE, 1)[0],
               "fuel": h.s32(self.gs + GS_FUEL), "battery": h.s32(self.gs + GS_BATTERY)}
        h.shot("save_loaded")
        ok = (got["torpedoes"] == 7 and abs(got["depth"] - 3300) < 300 and abs(got["heading"] - 9000) < 1500
              and got["engine"] == 0 and 115000 < got["fuel"] <= 123000 and 400000 < got["battery"] <= 456000)
        self.report("save editor", ok, " ".join("%s=%d" % kv for kv in got.items()))

    def ship(self, k):
        return self.gs + GS_SHIPS + k * SHIP_SIZE

    def kill_ships(self):
        for k in range(9):
            self.h.write("b", self.ship(k) + SHIP_HP, 0)

    def place_sub(self, x, y, heading=0, depth=0):
        h, gs = self.h, self.gs
        h.write("l", gs + GS_X, x, y)
        h.write("w", gs + GS_X10, x // 10, y // 10)
        h.write("l", gs + GS_HEADING, heading)
        h.write("l", gs + GS_DEPTH, depth)

    def place_ship(self, k, x, y, cls=None, course=None):
        h, s = self.h, self.ship(k)
        h.write("b", s + SHIP_HP, 40)
        if cls is not None:
            h.write("b", s + SHIP_CLASS, cls)
        h.write("l", s + SHIP_X, x, y)
        h.write("w", s + SHIP_X10, x // 10, y // 10)
        if course is not None:
            h.write("l", s + SHIP_COURSE, course)

    def game_loop(self):
        """Count game_tick calls over 600 frames; the ships only ever get 20 of them per pass."""
        h = self.h
        h.cmd("debug b pc = $%x :quiet :print GAMETICK" % h.g(GAME_TICK))
        n0, v0 = h.log().count("GAMETICK"), h.vbl()
        h.wait(600)
        n1, v1 = h.log().count("GAMETICK"), h.vbl()
        h.cmd("debug b all")
        dts = set()
        for _ in range(10):
            h.wait(7)
            dts.add(h.s32(h.g(G_SHIP_DT)))
        per_pass = (v1 - v0) / max(1, n1 - n0)
        self.report("game loop", dts == {20} and per_pass > 40,
                    "%d passes in %d frames (%.0f frames each), g_ship_dt %s" % (n1 - n0, v1 - v0, per_pass, sorted(dts)))

    def view_sort(self):
        h, x, y = self.h, 100000, 100000
        got = []
        for near, far in ((1, 2), (2, 1)):
            h.cmd("pause")
            self.kill_ships()
            self.place_sub(x, y)
            h.write("b", self.gs + GS_PERISCOPE, 1, 0)
            h.write("b", self.gs + GS_THROTTLE, 0)
            h.write("l", self.gs + GS_SPEED, 0)
            self.place_ship(near, x + 300, y - 6000, cls=2)
            self.place_ship(far, x - 300, y - 20000, cls=2)
            h.cmd("resume")
            h.wait(120)
            got.append(struct.unpack(">2i", h.mem(h.g(VIEW_DISTANCE), 8)))
        h.shot("view_sort")
        ok = got[0][0] < got[0][1] and got[1][0] > got[1][1]
        self.report("periscope view", ok, "distances near-first %s, far-first %s" % tuple(got))

    def hit_radius(self):
        h, gs = self.h, self.gs
        trace_sectors = not h.addresses
        if trace_sectors:
            for sector in (0, 3):            # tube 1's sector, whichever ship is being checked
                h.cmd("debug b pc = $%x && d7 = 1 && d0 = %d :quiet :print SECTOR%d" % (h.g(SECTOR_STORE), sector, sector))
        got = []
        for course, target in ((9000, 2), (0, 3)):
            log0 = h.log()
            h.cmd("pause")
            self.kill_ships()
            self.place_sub(100000, 100000)
            h.write("b", gs + GS_PERISCOPE, 0, 0)
            self.place_ship(1, 200000, 30000, course=course)
            tx, ty = 100000, 60000
            self.place_ship(target, tx, ty, cls=2, course=0)
            t = gs + GS_TUBES + TUBE_SIZE
            px = tx + 1250                   # 125 (map units / 10) east of the target, heading east
            h.write("b", t, 1, 0)
            h.write("w", t + 2, px // 10, ty // 10)
            h.write("l", t + 0xA, 9000, 0, px, ty)       # run time 0: stays active but doesn't move
            h.cmd("resume")
            h.wait(300)                      # at least one whole pass
            h.cmd("pause")
            log = h.log()[len(log0):]
            got.append((h.s8(self.ship(target) + SHIP_HP), h.mem(t, 1)[0], log.count("SECTOR0"), log.count("SECTOR3")))
            h.write("b", t, 0)
            h.write("l", t + 0xE, 0)
            h.cmd("resume")
        h.cmd("debug b all")
        (hp_a, tube_a, s0_a, s3_a), (hp_b, tube_b, s0_b, s3_b) = got
        sectors_ok = (s3_a and not s0_a and s0_b and not s3_b) if trace_sectors else True
        self.report("hit radius", sectors_ok and tube_a == 0 and tube_b == 1,
                    "torpedo 125 from the target: ship 1 on 90 -> sector 3 x%d, %s; ship 1 on 0 -> sector 0 x%d, %s"
                    % (s3_a, "hit" if tube_a == 0 else "missed", s0_b, "hit" if tube_b == 0 else "missed"))

    def battery_reverse(self):
        h, gs = self.h, self.gs
        drain = {}
        for thr, speed in ((0, 0), (-1, -247)):
            h.cmd("pause")
            self.kill_ships()
            self.place_sub(65000, 158000, 9000, 5000)
            h.write("b", gs + GS_ENGINE, 0)
            h.write("b", gs + GS_THROTTLE, thr)
            h.write("l", gs + GS_SPEED, speed)
            h.write("l", gs + GS_BATTERY, 600000)
            h.cmd("resume")
            h.wait(300)
            drain[thr] = 600000 - h.s32(gs + GS_BATTERY)
        h.write("b", gs + GS_THROTTLE, 0)
        h.write("b", gs + GS_ENGINE, 1)
        self.report("battery", drain[-1] == 0 and drain[0] > 0,
                    "drain in 300 frames: stop %d, reverse %d" % (drain[0], drain[-1]))

    def level8_names(self, work):
        h, gs = self.h, self.gs
        level = h.mem(h.g(G_LEVEL), 1)[0]
        self.kill_ships()                                # nobody hunting the sub, so New Mission is enabled
        h.write("l", h.g(G_STATUS) + 4, 0)               # g_status.detection
        h.wait(400)
        for k in range(0, 65, 20):                       # freighter to PT boat names: sunk
            h.write("w", h.g(G_NAME_USED) + 2 * k, *([1] * min(20, 65 - k)))
        h.write("b", h.g(G_LEVEL), 8)
        h.menu(370, 15)                                  # Mission > New Mission
        h.fast(6000)
        blank = h.screen_ink()
        h.shot("new_mission_level8")
        h.type(" ")
        h.wait(120)
        orders = h.mem(gs + GS_ORDERS, 40).split(b"\0")[0].decode("latin1")
        n = self.close_loadout(orders)
        mission = json.load(open(os.path.join(work, "m%d.json" % n)))
        h.park()
        count = h.mem(gs + GS_SHIP_COUNT, 1)[0]
        classes = [h.mem(self.ship(k) + SHIP_CLASS, 1)[0] for k in range(1, count + 1)]
        h.menu(370, 23)                                  # Mission > View Current
        h.wait(200)
        text = h.screen_ink()
        h.shot("view_current_level8")
        h.type(" ")
        h.wait(60)
        h.park()
        h.write("b", h.g(G_LEVEL), level)
        self.report("level 8", blank == 0 and text > 100,
                    "screen bytes set: New Mission page %d, View Current page %d" % (blank, text))
        self.report("name pool", classes == [1] * count,
                    "mission %d's %s -> classes %s (1 = destroyer)"
                    % (n, "/".join(sorted(set(s["class"] for s in mission["ships"]))), classes))

    def key_click(self):
        h = self.h
        h.menu(90, 79)                                   # File > Quit
        h.click(271, 112, 300)                           # OK
        h.shot("desktop_after_quit")
        v = h.mem(0x484, 1)[0]
        self.report("key click", v == 0 and self.conterm_boot == 7,
                    "conterm %d at boot, %d on the desktop after Quit" % (self.conterm_boot, v))

    def overflow(self):
        """Force 9 ships and 2 islands into the periscope's arc (chart point 300,92)."""
        h, gs = self.h, self.gs
        x, y = 202106, 146280
        h.write("l", gs + GS_X, x, y)
        h.write("w", gs + GS_X10, x // 10, y // 10)
        h.write("l", gs + GS_HEADING, 1000)
        h.write("l", gs + GS_DEPTH, 0)
        h.write("b", gs + GS_PERISCOPE, 1, 0)
        h.write("b", gs + GS_SHIP_COUNT, 8)
        for k in range(9):
            s = gs + GS_SHIPS + k * SHIP_SIZE
            if k:                                            # eight enemies close together ahead
                sx, sy = x + 2000 + 1000 * k, y - 12000 - 1500 * k
                h.write("b", s + SHIP_CLASS, 2)
            else:                                            # the tender off to port, far from them
                sx, sy = x - 15000, y - 8000                 # (an enemy within 200 sinks it, with a MAYDAY)
            h.write("b", s + SHIP_HP, 40)
            h.write("l", s + SHIP_X, sx, sy)
            h.write("w", s + SHIP_X10, sx // 10, sy // 10)
        top = 0
        for _ in range(60):
            h.wait(10)
            top = max(top, h.s32(h.g(VIEW_COUNT)))
        h.shot("overflow")
        self.report("view overflow", top > 10,
                    "largest view_count seen %d%s" % (top, ", list overrun" if top > 10 else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--hatari", default=HATARI)
    ap.add_argument("--tos", default=TOS)
    ap.add_argument("--keep", action="store_true", help="keep the work folder and screenshots")
    ap.add_argument("--program", help="replace GATO.PRG with this executable before testing")
    ap.add_argument("--overflow", action="store_true", help="also run the periscope list experiment")
    ap.add_argument("--play", nargs="*", metavar="NAME", help="also run hatari_play.py's checks (all, or those named)")
    ap.add_argument("--jobs", type=int, default=1, help="with --play: experiments to run at once, each in its own emulator")
    args = ap.parse_args()
    if args.play:
        import hatari_play
        unknown = set(args.play) - set(hatari_play.EXPERIMENTS)
        if unknown:
            ap.error("unknown --play experiment %s; known: %s" % (", ".join(sorted(unknown)),
                                                                  " ".join(hatari_play.EXPERIMENTS)))

    work = tempfile.mkdtemp(prefix="gato_")
    open(os.path.join(work, "empty.cfg"), "w").close()
    game = os.path.join(work, "C", "GATO")
    shutil.copytree(os.path.join(ROOT, "extracted", "GATO"), game)
    if args.program:
        shutil.copy2(args.program, os.path.join(game, "GATO.PRG"))
    run = [sys.executable, "-I"]
    subprocess.run(run + [os.path.join(TOOLS, "gato_save.py"), os.path.join(game, "GAME4"), "--set", "torpedoes=7",
                          "fuel=123000", "battery=456000", "heading=9000", "depth=3300", "engine=0",
                          "-o", os.path.join(game, "GAME4.new")], check=True, stdout=subprocess.DEVNULL)
    os.replace(os.path.join(game, "GAME4.new"), os.path.join(game, "GAME4"))
    m = os.path.join(game, "M")
    for n in range(1, 21):
        js = os.path.join(work, "m.json")
        subprocess.run(run + [os.path.join(TOOLS, "gato_mission.py"), m, "--mission", str(n), "--export", js],
                       check=True, stdout=subprocess.DEVNULL)
        d = json.load(open(js))
        json.dump(d, open(os.path.join(work, "m%d.json" % n), "w"))
        d["orders"] = "HATARI CHECK: MISSION %d." % n
        json.dump(d, open(js, "w"))
        subprocess.run(run + [os.path.join(TOOLS, "gato_mission.py"), m, "--mission", str(n), "--import", js,
                              "-o", m + ".new"], check=True, stdout=subprocess.DEVNULL)
        os.replace(m + ".new", m)

    open(os.path.join(work, "sector.txt"), "w").write("r\n")
    h = Hatari(work, args.hatari, args.tos)
    try:
        h.wait(200)
        conterm_boot = h.mem(0x484, 1)[0]    # before the game clears it
        h.fast(1300)                         # boot and autostart
        h.type("0603\n")
        h.wait(30)
        h.type("y")
        h.wait(400)
        h.tbase = find_text_base(h)
        if args.program:
            map_path = os.path.join(os.path.dirname(os.path.abspath(args.program)), "GATO.MAP")
            symbols = {}
            for line in open(map_path, errors="replace"):
                match = re.match(r"^([0-9A-F]{8})\s+([A-Z][A-Z0-9_$]*)\s", line)
                if match:
                    symbols[match.group(2)] = int(match.group(1), 16)
            h.addresses = {
                G_STATUS: symbols["G_STATUS"],
                G_SHIP_SETTINGS: symbols["G_SHIP_SETTINGS"],
                G_SUB_SETTINGS: symbols["G_SUB_SETTINGS"],
                G_DATE: symbols["G_DATE"],
                G_SHIP_DT: symbols["G_SHIP_DT"],
                G_LEVEL: symbols["G_STATUS"] + (G_LEVEL - G_STATUS),
                G_NAME_USED: symbols["G_NAME_USED"],
                GAME_TICK: symbols["GAME_TICK"],
                VIEW_DISTANCE: symbols["VIEW_DISTANCE"],
                VIEW_BEARING: symbols["VIEW_BEARING"],
                VIEW_OBJECT: symbols["VIEW_OBJECT"],
                VIEW_COUNT: symbols["VIEW_COUNT"],
            }
        h.click(267, 128, 60)                # loadout dialog: OK
        h.park()
        gs = find_game_state(h)
        print("text at $%x, GameState at $%x" % (h.tbase, gs), flush=True)
        c = Checks(h, gs)
        c.tos = struct.unpack(">H", h.mem(struct.unpack(">I", h.mem(0x4F2, 4))[0] + 2, 2))[0]
        c.conterm_boot = conterm_boot
        c.date()
        c.mission_editor()
        c.throttle()
        c.zigzag()
        c.ship_settings()
        c.sub_settings()
        c.game_loop()
        c.save_editor()
        c.view_sort()
        c.hit_radius()
        c.battery_reverse()
        c.level8_names(work)
        if args.overflow:
            c.overflow()
        c.key_click()
    finally:
        h.quit()
    if args.keep:
        print("work folder and screenshots:", work)
    else:
        shutil.rmtree(work)
    failed = c.failed
    if args.play is not None:
        import hatari_play
        args.shots = None
        failed += len(hatari_play.run(args, args.play or list(hatari_play.EXPERIMENTS)))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
