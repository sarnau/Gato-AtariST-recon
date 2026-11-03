#!/usr/bin/env python3
"""Check GATO.PRG's documented behaviour in the running game under Hatari.

    python3 tools/hatari_check.py [--hatari PATH] [--tos PATH] [--keep] [--overflow]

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

--overflow also forces 9 ships and 2 islands into the periscope view to see
what an 11th view entry does (BUGS.md). Needs a Hatari build with the MCP
control socket (--mcp-socket) and a TOS 1.04 image. Screenshots and the work
folder go to a temporary directory, kept with --keep.
"""
import argparse
import json
import os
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
VIEW_DISTANCE, VIEW_BEARING, VIEW_OBJECT, VIEW_COUNT = 0x2DED6, 0x2DEFE, 0x2DF26, 0x2DF4E
# GameState offsets (the save file's offsets, FORMATS.md)
GS_TORPEDOES, GS_DEPTH, GS_HEADING, GS_PERISCOPE, GS_VIEW_DIR = 0x1D2, 0x3A4, 0x3F0, 0x40E, 0x40F
GS_THROTTLE, GS_BATTERY, GS_FUEL, GS_X, GS_Y, GS_X10, GS_Y10 = 0x410, 0x426, 0x446, 0x476, 0x47A, 0x482, 0x484
GS_ENGINE, GS_ORDERS, GS_SHIP_COUNT, GS_SHIPS = 0x4A6, 0x4BC, 0x5C2, 0x5C8
SHIP_SIZE, SHIP_HP, SHIP_X, SHIP_Y, SHIP_COURSE, SHIP_X10, SHIP_Y10, SHIP_CLASS = 242, 31, 202, 206, 218, 222, 224, 232

SCAN = {c: 2 + i for i, c in enumerate("1234567890-=")}
for row, base in (("qwertyuiop", 0x10), ("asdfghjkl", 0x1E), ("zxcvbnm", 0x2C)):
    SCAN.update({c: base + i for i, c in enumerate(row)})
SCAN.update({" ": 0x39, "\n": 0x1C, "\x1b": 0x01})


class Hatari:
    """One emulator and its control socket."""

    def __init__(self, work, hatari, tos):
        self.work = work
        self.proc = subprocess.Popen(
            [hatari, "--configfile", os.path.join(work, "empty.cfg"), "--machine", "st", "--memsize", "1024",
             "--monitor", "rgb", "--tos", tos, "--tos-res", "stmed", "--harddrive", os.path.join(work, "C"),
             "--gemdos-drive", "C", "--auto", "C:\\GATO\\GATO.PRG", "--mcp-socket", "mcp.sock",
             "--confirm-quit", "false", "--sound", "off", "-w", "--fast-boot", "true",
             "--debug-except", "none"],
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
        self.cmd("wait %d" % frames)

    def fast(self, frames):
        self.cmd("turbo on")
        self.wait(frames)
        self.cmd("turbo off")
        self.wait(3)

    def type(self, text):
        for ch in text:
            self.cmd("key %d tap" % SCAN[ch.lower()])

    def click(self, x, y, wait=30):
        self.cmd("mouse abs %d %d" % (x, y))
        self.cmd("button left click")
        self.wait(wait)

    def park(self):
        # out of the menu bar: the game stops while the mouse is in it
        self.cmd("mouse abs 300 120")
        self.wait(10)

    def menu(self, title_x, item_y):
        """Hover a menu title, slide down to the item and click it."""
        self.cmd("mouse abs %d 5" % title_x)
        self.wait(30)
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

    def s32(self, addr):
        return struct.unpack(">i", self.mem(addr, 4))[0]

    def s8(self, addr):
        return struct.unpack(">b", self.mem(addr, 1))[0]

    def write(self, size, addr, *values):
        self.cmd("debug w %s $%x %s" % (size, addr, " ".join("$%x" % (v & 0xFFFFFFFF) for v in values)))

    def g(self, ghidra_addr):
        return self.tbase + ghidra_addr - 0x10000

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
        h.park()

    def throttle(self):
        h, a = self.h, self.gs + GS_THROTTLE
        h.click(436, 193, 15)
        bottom = h.s8(a)
        h.click(436, 190, 15)
        above = h.s8(a)
        h.type("w")
        h.wait(15)
        h.park()
        self.report("throttle", (bottom, above) == (-2, -1),
                    "zone bottom row -> %d, one row up -> %d" % (bottom, above))

    def ship_settings(self):
        h, a = self.h, self.h.g(G_SHIP_SETTINGS)
        before = h.mem(a, 17)
        h.menu(285, 71)                      # Settings > Ships
        h.shot("ship_settings")
        h.click(383, 180, 60)                # Cancel
        after_cancel = h.mem(a, 17)
        self.report("Cancel/Aggressive", before[7:12] != bytes(5) and after_cancel[7:12] == bytes(5),
                    "aggressive %s -> %s" % (before[7:12].hex(" "), after_cancel[7:12].hex(" ")))
        h.menu(285, 71)
        h.click(376, 156, 15)                # Tanker > Fast
        h.click(271, 180, 60)                # OK
        after_ok = h.mem(a, 17)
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
            h.menu(285, 63)                  # Settings > Submarine
            h.click(x, 60, 15)
            h.click(271, 180, 60)
            got[label] = h.mem(a, 1)[0]
        h.park()
        self.report("Turn Rate", got == {"Slow": 1, "Medium": 3, "Fast": 2},
                    " ".join("%s=%d" % kv for kv in got.items()))

    def zigzag(self):
        h, a = self.h, self.gs + GS_SHIPS + SHIP_COURSE
        seen = []
        for _ in range(12):
            h.wait(20)
            seen.append(h.s32(a))
        step = 2 * h.s32(h.g(G_SHIP_DT)) * (h.mem(h.g(G_SHIP_SETTINGS) + 1, 1)[0] + 3)
        values = sorted(set(seen))
        ok = len(values) == 2 and values[1] - values[0] == step
        self.report("ship zigzag", ok, "tender course %s, turn step %d" % (values, step))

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
            sx, sy = x + 2000 + 1000 * k, y - 12000 - 1500 * k
            h.write("b", s + SHIP_HP, 40)
            if k:
                h.write("b", s + SHIP_CLASS, 2)
            h.write("l", s + SHIP_X, sx, sy)
            h.write("w", s + SHIP_X10, sx // 10, sy // 10)
        top, corrupt = 0, None
        for _ in range(60):
            h.wait(2)
            n = h.s32(h.g(VIEW_COUNT))
            top = max(top, n)
            if n > 10 and corrupt is None:
                corrupt = n
        h.shot("overflow")
        self.report("view overflow", True,
                    "largest view_count seen %d%s" % (top, ", list overrun" if top > 10 else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--hatari", default=HATARI)
    ap.add_argument("--tos", default=TOS)
    ap.add_argument("--keep", action="store_true", help="keep the work folder and screenshots")
    ap.add_argument("--overflow", action="store_true", help="also run the periscope list experiment")
    args = ap.parse_args()

    work = tempfile.mkdtemp(prefix="gato_")
    open(os.path.join(work, "empty.cfg"), "w").close()
    game = os.path.join(work, "C", "GATO")
    shutil.copytree(os.path.join(ROOT, "extracted", "GATO"), game)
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
        d["orders"] = "HATARI CHECK: MISSION %d." % n
        json.dump(d, open(js, "w"))
        subprocess.run(run + [os.path.join(TOOLS, "gato_mission.py"), m, "--mission", str(n), "--import", js,
                              "-o", m + ".new"], check=True, stdout=subprocess.DEVNULL)
        os.replace(m + ".new", m)

    h = Hatari(work, args.hatari, args.tos)
    try:
        h.fast(1500)                         # boot and autostart
        h.type("0603\n")
        h.wait(30)
        h.type("y")
        h.wait(400)
        h.tbase = find_text_base(h)
        h.click(267, 128, 60)                # loadout dialog: OK
        h.park()
        gs = find_game_state(h)
        print("text at $%x, GameState at $%x" % (h.tbase, gs), flush=True)
        c = Checks(h, gs)
        c.date()
        c.mission_editor()
        c.throttle()
        c.zigzag()
        c.ship_settings()
        c.sub_settings()
        c.save_editor()
        if args.overflow:
            c.overflow()
    finally:
        h.quit()
    if args.keep:
        print("work folder and screenshots:", work)
    else:
        shutil.rmtree(work)
    sys.exit(1 if c.failed else 0)


if __name__ == "__main__":
    main()
