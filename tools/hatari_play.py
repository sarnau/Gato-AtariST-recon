#!/usr/bin/env python3
"""Play-throughs and measurements in Hatari, beyond hatari_check.py's checks.

    python3 tools/hatari_play.py [--shots DIR] [--keep] [NAME ...]

Each experiment boots its own copy of the game (see hatari_check.py for what
Hatari needs) and prints what it saw:

  shoal    a ship on the east and west shoals of quadrant 6's island: which
           way ship_move turns it (BUGS.md, shoal steering)
  rescue   mission 2 (Rescue, quadrant 10) from the orders to Growler's Flag
  mine     mission 14 (Mine, quadrant 19): loadout, mine control, eight mines,
           the fuses, the return
  attack   level 5: spotted on the surface by a destroyer, gunfire, then depth
           charges at the last known depth and 14 ft away from it
  detect   the sound and sight scores ship_detect_sub computes, logged with
           the exact positions, checked against the formulas in MECHANICS.md
  save     File > Game 2 > Save, change things, Load; then Save and Load with
           slots whose files are missing
  resupply come alongside the tender low, damaged, with mines in three tubes
  radio    Special > Radio for help: the meeting point, the tender's speed
  timeout  let mission 2's time limit run out, then reach the shoal
  oxygen   run out of oxygen at 50 ft, from 9,000 and from 9,001
  speed    throttle 1 on the battery with and without Rapid Sub
  levels   torpedo damage at levels 0, 5 and 9; gunfire range at 1, 5 and 9

Each experiment ends in PASS/FAIL lines like hatari_check.py's; the exit
status is 1 if any failed. hatari_check.py --play runs them after its own.

New Mission picks a mission from the frame counter, so for rescue and mine
missions 1-15 in the work copy of M are all replaced by the one wanted.
Positions are moved in memory only to skip long approaches; the rest is played
with the game's own keys, menus and dialogs.
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hatari_check as hc  # noqa: E402
from hatari_check import (GS_DEPTH, GS_ENGINE, GS_HEADING, GS_PERISCOPE, GS_SHIPS, GS_SPEED,  # noqa: E402
                          GS_THROTTLE, GS_TORPEDOES, GS_X, GS_X10, SHIP_CLASS, SHIP_COURSE, SHIP_HP, SHIP_SIZE,
                          SHIP_X, SHIP_X10, SHIP_Y, find_game_state, find_text_base)

# Ghidra addresses
G_STATUS, G_PROGRESS, G_SHIP_SETTINGS = 0x2BAA8, 0x2BADC, 0x2BB04
G_HULL_DAMAGE = 0x2BA80
ISLAND_CHART_RECTS, ISLAND_QUADRANTS = 0x2CE5C, 0x2CEEC
SHOAL_COURSE = 0x16266        # ship_move: D0 = course_to(ship, island point), before + 180
SOUND_SCORE = 0x15688         # ship_detect_sub: cmpi.l #780,D0
SIGHT_SCORE = 0x15858         # ship_detect_sub: cmpi.l #900,-24(A6); D0 holds the same score
DAMAGE_SYSTEM = 0x15946
ATTACK = 0x1637C              # ship_move: moveq #60 -> attack cooldown, an aggressive ship's attack attempt
CHARGE_MISS = 0x164A4         # ship_move: cmpi.l #300,D0, D0 = the depth charge's miss distance
# g_status fields
ST_TENDER_VISIT = 0x23
ST_ALARM, ST_DETECTION, ST_ATTACK, ST_LAST_X, ST_LAST_Y, ST_LAST_DEPTH = 0, 4, 8, 0xC, 0x10, 0x14
ST_DAYTIME, ST_TIME_SCALE, ST_LEVEL, ST_AGROUND, ST_AFLOAT, ST_DAMAGED = 0x1E, 0x21, 0x22, 0x24, 0x25, 0x26
# g_progress fields
PR_CLOCK, PR_DESTROY, PR_RESCUE, PR_MINE, PR_COUNT, PR_TASK = 0, 4, 8, 0xC, 0x10, 0x18
# GameState
GS_MINES, GS_LAID, GS_TUBES, TUBE = 0x0F2, 0x13C, 0x1D6, 0x26
GS_ACCOMPLISHED = 0x5BD
GS_FUEL, GS_BATTERY, GS_OXYGEN = 0x446, 0x426, 0x466
WAYPOINT_X, WAYPOINT_Y = 34, 118   # ShipSlot: s32 x 21 each; entry 0 is Radio for help's meeting point
SYSTEMS = ["periscope", "control room", "radar", "speed gauge", "depth gauge", "heading gauge", "aft torpedo room",
           "forward torpedo room", "radio", "fuel tank", "battery", "engine room", "rudder", "dive planes"]


def chart(x, y):
    """Map units -> patrol chart pixel, as island_at is called."""
    return x // 727 + 22, y // 1590


def quadrant(x, y):
    return (3 - y // 50000) * 5 + x // 50000 + 1


class Terrain:
    """P.1's terrain map, read as island_at reads it (see terrain_overlay.py)."""

    def __init__(self):
        self.neo = open(os.path.join(hc.ROOT, "extracted", "GATO", "P.1"), "rb").read()[128:]

    def at(self, cx, cy):
        o, bit = (70 + cy) * 160 + ((248 + cx) // 16) * 4, 15 - (248 + cx) % 16
        w0, w1 = struct.unpack_from(">HH", self.neo, o)
        return ((w0 >> bit) & 1) | (((w1 >> bit) & 1) << 1)   # 0 land, 2 shoal (VDI colours 0 and 3)

    def kind(self, x, y):
        return {0: "land", 2: "shoal"}.get(self.at(*chart(x, y)), "water")

    def quadrant_pixels(self, q, value):
        qx, qy = (q - 1) % 5, 3 - (q - 1) // 5
        return [(cx, cy) for cx in range(22 + qx * 50000 // 727, 22 + (qx + 1) * 50000 // 727)
                for cy in range(qy * 50000 // 1590, (qy + 1) * 50000 // 1590)
                if 0 <= cx < 370 and 0 < cy < 129 and self.at(cx, cy) == value]


def centre(px):
    """Map-unit centre of a list of chart pixels."""
    return (sum(p[0] for p in px) / len(px) - 22) * 727 + 363, sum(p[1] for p in px) / len(px) * 1590 + 795


class Game:
    """The game in one emulator, shared by the experiments of a run.

    The first experiment boots it and saves the machine's state; every later
    one restores that state (about a second) instead of booting again, and puts
    the game's files back as they were on the disk. Mission files and saves
    live on the host (GEMDOS drive C:), so they are reset by copying, not by
    the restore.
    """
    shared = None

    def __init__(self, args, mission=None, files=None):
        self.args = args
        first = Game.shared is None
        if first:
            self.work = tempfile.mkdtemp(prefix="gatop_")
            open(os.path.join(self.work, "empty.cfg"), "w").close()
        else:
            self.work = Game.shared.work
        game = os.path.join(self.work, "C", "GATO")
        shutil.rmtree(game, ignore_errors=True)
        shutil.copytree(os.path.join(hc.ROOT, "extracted", "GATO"), game)
        if mission:
            self.only_mission(os.path.join(game, "M"), mission)
        for name in files or ():
            os.remove(os.path.join(game, name))
        self.mission = mission
        if not first:
            self.h, self.gs = Game.shared.h, Game.shared.gs
            self.h.cmd("debug b all")
            self.h.restore_state(os.path.join(self.work, "boot.sav"))
            self.h.turbo(False)
            self.h.turbo(self.h.always_turbo)
            self.h.park()
            self.unstick()
            return
        h = self.h = hc.Hatari(self.work, args.hatari, args.tos)
        h.always_turbo = args.turbo
        h.wait(200)
        h.fast(1300)
        h.type("0603\n")
        h.wait(30)
        h.type("y")
        h.wait(400)
        h.tbase = find_text_base(h)
        h.click(267, 128, 60)                # loadout dialog: OK
        h.park()
        self.gs = find_game_state(h)
        self.h = h
        if not self.running():
            self.close_dialog(267, 128)
        h.save_state(os.path.join(self.work, "boot.sav"))
        h.turbo(args.turbo)
        Game.shared = self

    def only_mission(self, m, n):
        run = [sys.executable, "-I", os.path.join(hc.TOOLS, "gato_mission.py"), m]
        js = os.path.join(self.work, "m.json")
        subprocess.run(run + ["--mission", str(n), "--export", js], check=True, stdout=subprocess.DEVNULL)
        for k in range(1, 16):
            subprocess.run(run + ["--mission", str(k), "--import", js, "-o", m + ".new"], check=True,
                           stdout=subprocess.DEVNULL)
            os.replace(m + ".new", m)

    def close(self):
        """The emulator stays up for the next experiment; finish() shuts it down."""

    @staticmethod
    def finish(args):
        g, Game.shared = Game.shared, None
        if g:
            g.h.quit()
            if args.keep:
                say("work folder:", g.work)
            else:
                shutil.rmtree(g.work)

    # memory
    def st(self, off, fmt=">i"):
        return struct.unpack(fmt, self.h.mem(self.h.g(G_STATUS) + off, struct.calcsize(fmt)))[0]

    def pr(self, off, fmt=">i"):
        return struct.unpack(fmt, self.h.mem(self.h.g(G_PROGRESS) + off, struct.calcsize(fmt)))[0]

    def gsv(self, off, fmt=">i"):
        return struct.unpack(fmt, self.h.mem(self.gs + off, struct.calcsize(fmt)))[0]

    def damaged(self):
        flags = self.h.mem(self.h.g(G_STATUS) + ST_DAMAGED, 14)
        return [SYSTEMS[i] for i in range(14) if flags[i]]

    def ship(self, k):
        return self.gs + GS_SHIPS + k * SHIP_SIZE

    def ship_xy(self, k):
        return struct.unpack(">ii", self.h.mem(self.ship(k) + SHIP_X, 8))

    def sub_xy(self):
        return struct.unpack(">ii", self.h.mem(self.gs + GS_X, 8))

    def place_sub(self, x, y, heading, depth=0):
        h = self.h
        h.write("l", self.gs + GS_X, int(x), int(y))
        h.write("w", self.gs + GS_X10, int(x) // 10, int(y) // 10)
        h.write("l", self.gs + GS_HEADING, heading)
        h.write("l", self.gs + GS_DEPTH, depth)

    def place_ship(self, k, x, y, cls=None, course=None):
        h, s = self.h, self.ship(k)
        h.write("b", s + SHIP_HP, 40)
        if cls is not None:
            h.write("b", s + SHIP_CLASS, cls)
        h.write("l", s + SHIP_X, int(x), int(y))
        h.write("w", s + SHIP_X10, int(x) // 10, int(y) // 10)
        if course is not None:
            h.write("l", s + SHIP_COURSE, course)

    def kill_ships(self, keep=()):
        for k in range(1, 9):
            if k not in keep:
                self.h.write("b", self.ship(k) + SHIP_HP, 0)

    # the game's own controls
    def key(self, ch, wait=20):
        self.h.type(ch)
        self.h.wait(wait)

    def press(self, ch, check, tries=5):
        """A key the game reads between passes can be missed: press it until check() is true."""
        for _ in range(tries):
            self.key(ch, 60)
            if check():
                return True
        return False

    def engine(self, ch):
        return self.press(ch, lambda: self.gsv(GS_ENGINE, ">B") == {"b": 0, "o": 1, "d": 2}[ch])

    def throttle(self, ch):
        return self.press(ch, lambda: self.gsv(GS_THROTTLE, ">b") == {"w": 0, "e": 1, "r": 2, "t": 3, "y": 4, "q": -1}[ch])

    def running(self, frames=200):
        """Is the game loop going? The sub tender is always under way, so it moves unless a dialog is open."""
        before = self.ship_xy(0)
        self.h.wait(frames)
        return self.ship_xy(0) != before

    def unstick(self):
        """If a dialog or alert is still waiting (a missed click or key), close it: Return for an alert,
        then the loadout dialog's OK, then the OK of the other small dialogs."""
        for fix in (lambda: self.ok(), lambda: self.h.click(267, 128, 60), lambda: self.h.click(271, 112, 60)):
            if self.running():
                return True
            fix()
            self.h.park()
        return self.running()

    def close_dialog(self, x, y, tries=4):
        """Click a dialog's button, again if the click was missed and the game is still waiting."""
        for _ in range(tries):
            self.h.click(x, y, 60)
            self.h.park()
            if self.running():
                return True
        return False

    def load_mines(self, tubes):
        """On the map screen's mine-control panel, click each tube until it holds a mine (a key or a click
        can fall between two polls of the game loop)."""
        h = self.h
        for k in tubes:
            slot = self.gs + GS_TUBES + k * TUBE + 1
            for _ in range(5):
                if h.mem(slot, 1)[0] == 1:
                    break
                self.key("m", 120)           # the map screen; ignored if it is already showing
                h.click(49 + 37 * ((k - 1) % 5), 100 if k <= 5 else 113, 60)

    def ok(self, wait=60):
        """Close an alert box (OK is the default button) with Return."""
        self.h.cmd("key 28 tap")
        self.h.wait(wait)

    def new_mission(self):
        h = self.h
        for _ in range(3):                   # a menu click can fall between two polls of the game loop
            self.unstick()                   # and a stray one can leave another dialog open
            h.menu(370, 15)                  # Mission > New Mission
            h.fast(6000)                     # the orders in Morse
            self.shot("orders")
            h.type(" ")
            h.wait(120)
            h.park()
            if self.header()["quadrant"]:
                break
        return self.orders()

    def any_mission(self):
        """Start a mission so that ship_move and ship_detect_sub run (GAME0 has none); close a Mine loadout.
        The first time its state is saved, and later calls restore it instead of sitting through the Morse."""
        state = os.path.join(self.work, "mission.sav")
        if os.path.exists(state):
            self.h.restore_state(state)
            self.h.turbo(False)
            self.h.turbo(self.h.always_turbo)
            self.unstick()
            return
        self.new_mission()
        if self.header()["category"] == 3:
            self.close_dialog(267, 128)                          # the loadout dialog: OK
        self.unstick()
        self.h.save_state(state)

    def orders(self):
        return self.h.mem(self.gs + 0x4BC, 256).split(b"\0")[0].decode("latin1")

    def header(self):
        b = self.h.mem(self.gs + 0x5BC, 7)
        return dict(required=b[0], accomplished=b[1], category=b[2], quadrant=b[4], hours=b[5], ships=b[6])

    def rapid_sub(self):
        self.h.menu(448, 15)                 # Special > Rapid Sub

    def report(self, which):
        """Reports menu: Radar, Exec, TargetBook, TimeLeft, Captain's Log, Growler's Flag."""
        self.h.menu(200, {"radar": 15, "exec": 23, "timeleft": 39, "log": 55, "flag": 63}[which])
        self.h.wait(120)

    def shot(self, name):
        self.h.shot(name)
        if self.args.shots:
            src = os.path.join(self.work, name + ".png")
            for _ in range(20):
                if os.path.exists(src):
                    break
                self.h.wait(5)
            os.makedirs(self.args.shots, exist_ok=True)
            shutil.copy(src, os.path.join(self.args.shots, "%s.png" % name))

    def until(self, test, frames, step=60, turbo=True):
        """Run until test() is true or `frames` have passed; return the frames used."""
        h, used = self.h, 0
        h.turbo(turbo or h.always_turbo)
        try:
            while used < frames:
                h.wait(step)
                used += step
                if test():
                    break
        finally:
            h.turbo(False)
            h.wait(3)
        return used

    def log_mark(self):
        return len(self.h.log())

    def log_since(self, mark):
        return self.h.log()[mark:]


def say(*a):
    print(*a, flush=True)


FAILED = []


def check(name, ok, detail=""):
    """One PASS/FAIL line, as hatari_check.py prints them."""
    print("%s  %-16s %s" % ("PASS" if ok else "FAIL", name, detail), flush=True)
    if not ok:
        FAILED.append(name)


# --- experiments ---------------------------------------------------------------------------------

def exp_shoal(args):
    """Put a ship on quadrant 6's east shoal and on its west shoal, heading north, and log the course
    ship_move picks (course_to the steering point + 180) and the ship's track."""
    t = Terrain()
    g = Game(args)
    h = g.h
    try:
        g.any_mission()
        land, shoal = t.quadrant_pixels(6, 0), t.quadrant_pixels(6, 2)
        cx, cy = centre(land)
        rects = struct.unpack(">48h", h.mem(h.g(ISLAND_CHART_RECTS), 96))
        quads = struct.unpack(">12i", h.mem(h.g(ISLAND_QUADRANTS), 48))
        i = quads.index(6)
        top, left, bottom, right = rects[4 * i:4 * i + 4]
        px, py = (left + right - 38) * 460, (top + bottom) * 460
        say("quadrant 6: island centre (%d, %d), steering point (%d, %d), %+d, %+d"
            % (cx, cy, px, py, px - cx, py - cy))
        mid = round(sum(p[1] for p in land) / len(land))
        row = sorted(p[0] for p in shoal if p[1] == mid)
        east, west = max(row), min(row)
        open(os.path.join(g.work, "d0.txt"), "w").write("r\n")
        h.cmd("debug b pc = $%x :trace :quiet :file d0.txt" % h.g(SHOAL_COURSE))
        seen = {}
        for side, (ex, ey) in (("east", (east, mid)), ("west", (west, mid))):
            h.cmd("pause")
            g.kill_ships()
            h.write("l", h.g(G_STATUS) + ST_DETECTION, 0)
            g.place_sub(240000, 190000, 0)                         # far away, quadrant 5
            x, y = (ex - 22) * 727 + 363, ey * 1590 + 795
            g.place_ship(1, x, y, cls=2, course=0)
            mark = g.log_mark()
            h.cmd("resume")
            track, on_land = [], False
            h.turbo(True)
            for _ in range(60):
                h.wait(100)
                sx, sy = g.ship_xy(1)
                kind = t.kind(sx, sy)
                on_land |= kind == "land"
                track.append((chart(sx, sy), g.gsv(GS_SHIPS + SHIP_SIZE + SHIP_COURSE) // 100, kind))
            h.turbo(False)
            d0 = [int(v, 16) & 0xFFFF for v in re.findall(r"D0 ([0-9A-Fa-f]{8})", g.log_since(mark))]
            courses = sorted(set((v + 180) % 360 for v in d0))
            away = (90 if side == "east" else 270)
            say("%s shoal, chart (%d,%d): ship_move steers it to %s deg (away from the island would be about %d);"
                " track %s; %s" % (side, ex, ey, courses, away,
                                   " ".join("%s/%d/%s" % (p, c, k[0]) for p, c, k in track[::6]),
                                   "crossed onto land" if on_land else "never on land"))
            g.shot("shoal_%s" % side)
            seen[side] = (courses, on_land)
        h.cmd("debug b all")
        (ce, le), (cw, lw) = seen["east"], seen["west"]
        check("shoal steering", ce and all(270 < c < 360 for c in ce) and le and not lw,
              "east shoal steered to %s and onto land: %s; west shoal onto land: %s" % (ce, le, lw))
    finally:
        g.close()


def find_spot(t, q, kind, near=None):
    """A water pixel next to a pixel of `kind` in quadrant q, and the direction to it."""
    target = t.quadrant_pixels(q, {"land": 0, "shoal": 2}[kind])
    for cx, cy in sorted(target, key=lambda p: -p[0]):          # eastmost first
        for dx in range(3, 8):
            if t.at(cx + dx, cy) in (1, 3) and all(t.at(cx + k, cy) != 0 for k in range(1, dx + 1)):
                return (cx + dx - 22) * 727 + 363, cy * 1590 + 795, 27000    # head west onto it
    raise RuntimeError("no approach found")


def play_mission(args, n, act):
    """Common to rescue and mine: start mission n, run act(g), sail home, read Growler's Flag."""
    t = Terrain()
    g = Game(args, mission=n)
    h = g.h
    try:
        orders = g.new_mission()
        hd = g.header()
        say("mission %d orders: %r" % (n, orders[:90]))
        say("header: %s" % hd)
        act(g, t, hd)
        say("progress: count %d, task_done %d, clock %d frames"
            % (g.pr(PR_COUNT), g.pr(PR_TASK, ">B"), g.pr(PR_CLOCK)))
        h.cmd("pause")
        g.place_sub(100000 + 2500, 125000, 27000, 0)
        h.write("l", g.gs + GS_FUEL, 300000)
        h.cmd("resume")
        g.engine("d")
        g.throttle("y")
        frames = g.until(lambda: quadrant(*g.sub_xy()) == 7, 3000, step=30, turbo=False)
        h.wait(200)
        g.shot("m%d_complete" % n)
        for _ in range(5):                                       # "Congratulations": the tally follows its OK
            g.ok()
            if g.pr(PR_DESTROY) + g.pr(PR_RESCUE) + g.pr(PR_MINE):
                break
        done = g.pr(PR_DESTROY), g.pr(PR_RESCUE), g.pr(PR_MINE)
        say("crossed into quadrant 7 after %d frames: accomplished %d; destroy/rescue/mine done %d/%d/%d"
            % ((frames, g.gsv(GS_ACCOMPLISHED, ">B")) + done))
        kind = {2: "Rescue", 3: "Mine"}[hd["category"]]
        check("%s mission" % kind, g.gsv(GS_ACCOMPLISHED, ">B") == 1 and done == ((0, 1, 0) if kind == "Rescue"
                                                                                  else (0, 0, 1)),
              "mission %d accomplished, Growler's Flag destroy/rescue/mine %d/%d/%d" % ((n,) + done))
        g.throttle("w")
        g.report("flag")
        g.shot("m%d_flag" % n)
        g.ok()
        h.park()
    finally:
        g.close()


def exp_rescue(args):
    def act(g, t, hd):
        h, q = g.h, hd["quadrant"]
        x, y, heading = find_spot(t, q, "shoal")
        h.cmd("pause")
        g.kill_ships()                       # a calm approach; the check doesn't involve the ships
        g.place_sub(x, y, heading, 0)
        h.cmd("resume")
        say("sub placed at chart %s in quadrant %d (%s), heading west, surfaced" % (chart(x, y), quadrant(x, y),
                                                                                    t.kind(x, y)))
        g.engine("d")
        g.throttle("r")                      # throttle 2 on the diesels
        trace = []

        def done():
            sx, sy = g.sub_xy()
            trace.append((chart(sx, sy), t.kind(sx, sy), g.st(ST_AGROUND, ">B"), g.gsv(GS_SPEED)))
            return g.pr(PR_TASK, ">B") == 1
        frames = g.until(done, 3000, step=20, turbo=False)
        h.wait(150)
        g.shot("rescue_successful")
        say("after %d frames: %s" % (frames, " ".join("%s/%s/aground %d/speed %d" % p for p in trace[-4:])))
        g.ok(150)
        g.shot("rescue_return")
        g.ok()
        g.throttle("w")
    play_mission(args, 2, act)


def exp_mine(args):
    def act(g, t, hd):
        h, q = g.h, hd["quadrant"]
        g.shot("mine_loadout")
        h.click(383, 112, 15)                # 19:10
        h.click(267, 128, 60)                # OK
        h.park()
        say("after the loadout dialog: %d mines, %d torpedoes" % (g.gsv(GS_MINES, ">B"), g.gsv(GS_TORPEDOES)))
        # open water in the target quadrant, away from the enemy ships
        qx, qy = (q - 1) % 5, 3 - (q - 1) // 5
        ships = [g.ship_xy(k) for k in range(1, hd["ships"] + 1)]
        best = None
        for x in range(qx * 50000 + 4000, qx * 50000 + 46000, 3000):
            for y in range(qy * 50000 + 4000, qy * 50000 + 46000, 3000):
                if t.kind(x, y) == "water" and t.kind(x - 3000, y) == "water":
                    d = min(abs(x - sx) + abs(y - sy) for sx, sy in ships)
                    if not best or d > best[0]:
                        best = (d, x, y)
        _, x, y = best
        h.cmd("pause")
        g.place_sub(x, y, 27000, 4000)       # 40 ft: tubes work above 60 ft, and a live mine only hurts above 30
        h.write("b", g.gs + GS_ENGINE, 0)
        h.cmd("resume")
        say("sub at chart %s, quadrant %d, 40 ft, %d map units from the nearest enemy" % (chart(x, y), quadrant(x, y),
                                                                                         best[0]))
        g.load_mines(range(1, 9))
        loads = [g.h.mem(g.gs + GS_TUBES + k * TUBE + 1, 1)[0] for k in range(1, 11)]
        g.shot("mine_control")
        say("mine control: tubes loaded %s, mines left %d" % (loads, g.gsv(GS_MINES, ">B")))
        g.key("p", 120)
        h.cmd("key 1 tap")                   # Esc: bow doors
        h.wait(60)
        g.key("-", 60)                       # stern doors
        g.engine("b")
        g.throttle("e")                      # throttle 1 on the battery, so the mines are spread out
        for k in range(1, 9):
            tube = g.gs + GS_TUBES + k * TUBE
            if not g.press("1234567890"[k - 1], lambda: h.mem(tube, 1)[0] == 1):
                say("tube %d did not fire" % k)
            h.wait(90)
        laid = struct.unpack(">30i", h.mem(g.gs + GS_LAID + 12, 120))
        mines = [(laid[3 * i], laid[3 * i + 1], laid[3 * i + 2]) for i in range(10)]
        say("laid: %s" % [(m[0], quadrant(m[1] * 10, m[2] * 10)) for m in mines if m[0] == 7200 or 0 < m[0] <= 7200])
        g.throttle("w")
        g.rapid_sub()
        fuse = []

        def armed():
            laid = struct.unpack(">30i", h.mem(g.gs + GS_LAID + 12, 120))
            fuse.append((g.pr(PR_COUNT), laid[0]))
            return g.pr(PR_TASK, ">B") == 1
        frames = g.until(armed, 40000, step=200)
        h.wait(150)
        say("Rapid Sub on: count %s after %d frames (first mine's timer %s)"
            % ([c for c, _ in fuse[::max(1, len(fuse) // 8)]], frames, [f for _, f in fuse[::max(1, len(fuse) // 8)]]))
        g.shot("mines_laid")
        g.ok(150)
        g.shot("mines_return")
        g.ok()
        g.rapid_sub()
    play_mission(args, 14, act)


def exp_attack(args):
    """Level 5. A destroyer 1,200 (map units / 10) east of a stopped, surfaced sub."""
    g = Game(args)
    h = g.h
    try:
        g.any_mission()
        h.cmd("pause")
        g.kill_ships()
        h.write("b", h.g(G_STATUS) + ST_LEVEL, 5)
        x, y = 120000, 160000                # quadrant 3, open water
        g.place_sub(x, y, 0, 0)
        h.write("b", g.gs + GS_ENGINE, 1)
        g.place_ship(1, x + 12000, y, cls=1, course=27000)
        h.write("l", h.g(G_STATUS) + ST_DETECTION, 0)
        h.cmd("debug b pc = $%x :quiet :print DAMAGE" % h.g(DAMAGE_SYSTEM))
        h.cmd("resume")
        mark = g.log_mark()
        samples = []

        def step():
            sx, sy = g.ship_xy(1)
            d = int(((sx - x) ** 2 + (sy - y) ** 2) ** 0.5) // 10
            samples.append((d, g.st(ST_DETECTION), list(g.damaged())))
            return d < 250
        g.until(step, 20000, step=30, turbo=False)
        spotted = next((s for s in samples if s[1] > 9000), None)
        say("spotted at %s (map units / 10)" % (spotted[0] if spotted else None))
        hits = g.log_since(mark).count("DAMAGE")
        say("gunfire while the destroyer closed from %d to %d: %d hits, damaged %s"
            % (samples[0][0], samples[-1][0], hits, g.damaged()))
        check("gunfire", spotted and hits > 0, "level 5, surfaced: %d hits on the way in" % hits)
        g.shot("attack_gunfire")
        g.report("exec")
        g.shot("attack_exec")
        g.ok()
        h.park()
        open(os.path.join(g.work, "d0.txt"), "w").write("r\n")
        h.cmd("debug b pc = $%x :trace :quiet :print CHARGE :file d0.txt" % h.g(CHARGE_MISS))

        def charges(level, depth, last_depth, label):
            h.cmd("pause")
            h.write("b", h.g(G_STATUS) + ST_LEVEL, level)
            h.write("b", h.g(G_STATUS) + ST_DAMAGED, *([0] * 14))
            h.write("l", h.g(G_HULL_DAMAGE), 0)
            g.place_sub(x, y, 0, depth)
            h.write("b", g.gs + GS_ENGINE, 1)            # power off: as quiet as the sub gets
            h.write("b", g.gs + GS_THROTTLE, 0)
            h.write("l", g.gs + GS_SPEED, 0)
            g.place_ship(1, x + 3000, y, cls=1, course=27000)
            h.write("l", h.g(G_STATUS) + ST_DETECTION, 18000)
            h.write("l", h.g(G_STATUS) + ST_LAST_X, x // 10, y // 10, last_depth)
            h.write("l", h.g(G_STATUS) + ST_ATTACK, 0)
            mark = g.log_mark()
            h.cmd("resume")
            seen = []
            for _ in range(100):                                 # until the ship has passed over and dropped two
                h.wait(30)
                seen.append((g.st(ST_LAST_DEPTH), g.ship_xy(1)))
                if len(seen) >= 40 and g.log_since(mark).count("CHARGE") >= 2:
                    break
            log = g.log_since(mark)
            assert g.st(ST_AFLOAT, ">B") == 3, "sub lost"
            misses = [int(re.findall(r"D0 ([0-9A-Fa-f]{8})", chunk)[-1], 16) for chunk in log.split("CHARGE")[:-1]]
            say("level %d, %s: sub at %d, last known depth %d -> %s; charges with miss %s; damage_subsystem called"
                " %d times, damaged %s" % (level, label, depth, last_depth, sorted(set(s[0] for s in seen)), misses,
                                 log.count("DAMAGE"), g.damaged()))
            return sorted(set(s[0] for s in seen)), misses, log.count("DAMAGE")
        got = {}
        for level in (5, 0):
            got[level, 0] = charges(level, 4500, 4500, "at the last known depth")
            got[level, 15] = charges(level, 4500 + 1500, 4500, "15 ft below it")
            got[level, 13] = charges(level, 4500 + 1300, 4500, "13 ft below it")
        check("depth charges", got[0, 0][2] > 0 and got[0, 15][0] == [4500] and got[0, 15][1]
              and min(got[0, 15][1]) >= 14 and got[0, 15][2] == 0 and min(got[0, 13][1] or [99]) < 14,
              "level 0: on the spot %d hits; 15 ft off misses %s, %d hits; 13 ft off misses %s"
              % (got[0, 0][2], got[0, 15][1], got[0, 15][2], got[0, 13][1]))
        check("charges re-aimed", 6000 in got[5, 15][0] and got[5, 15][2] > 0,
              "level 5: the ship heard the sub 15 ft off and set its charges to %s" % got[5, 15][0])
        h.cmd("debug b all")
    finally:
        g.close()


def exp_detect(args):
    """Log the scores ship_detect_sub computes and check them against the formulas."""
    g = Game(args)
    h = g.h
    try:
        g.any_mission()
        sub_at, ship_at = g.gs + GS_X10, g.ship(1) + SHIP_X10
        # sub and ship position, depth, throttle, engine, level, as the game has them at the check
        dump = (sub_at, ship_at, g.gs + GS_DEPTH, g.gs + GS_THROTTLE, g.gs + GS_ENGINE, h.g(G_STATUS) + ST_LEVEL)
        open(os.path.join(g.work, "snd.txt"), "w").write("r\n" + "".join("m $%x-$%x\n" % (a, a + 4) for a in dump))
        # no :print marker: it can reach the log out of step with the dump, so each dump is told apart by its PC
        h.cmd("debug b pc = $%x :trace :quiet :file snd.txt" % h.g(SOUND_SCORE))
        h.cmd("debug b pc = $%x :trace :quiet :file snd.txt" % h.g(SIGHT_SCORE))
        pcs = {"%08x" % h.g(SOUND_SCORE): "SOUND", "%08x" % h.g(SIGHT_SCORE): "SIGHT"}
        x, y = 120000, 160000
        results = []
        configs = [
            # label, level, engine (0 elec, 1 off, 2 diesel), throttle, depth, periscope, night, distances
            ("power off, surfaced", 0, 1, 0, 0, 0, 0, (400, 800, 1200, 2000)),
            ("power off, level 5", 5, 1, 0, 3000, 0, 0, (600, 1200, 1800)),
            ("battery throttle 2, 50 ft", 0, 0, 2, 5000, 0, 0, (800, 1500, 2500)),
            ("diesels throttle 4, surfaced", 0, 2, 4, 0, 0, 0, (2000, 3000, 4400)),
            ("periscope up, 30 ft", 0, 1, 0, 3000, 1, 0, (500, 700, 900)),
            ("surfaced, night", 0, 1, 0, 0, 0, 1, (600, 900, 1200)),
        ]
        for label, level, engine, thr, depth, scope, night, dists in configs:
            for d in dists:
                for _ in range(4):
                    h.cmd("pause")
                    g.kill_ships()
                    h.write("b", h.g(G_STATUS) + ST_LEVEL, level)
                    h.write("b", h.g(G_STATUS) + ST_DAYTIME, 0 if night else 0xFF)
                    h.write("l", h.g(G_STATUS) + ST_DETECTION, 0)
                    g.place_sub(x, y, 0, depth)
                    h.write("b", g.gs + GS_ENGINE, engine)
                    h.write("b", g.gs + GS_THROTTLE, thr)
                    h.write("l", g.gs + GS_SPEED, [0, 247, 495, 742, 990][thr] * (2 if engine == 2 else 1))
                    h.write("b", g.gs + GS_PERISCOPE, scope)
                    g.place_ship(1, x + d * 10, y, cls=2, course=0)
                    h.cmd("resume")
                    # the pause can fall inside ship_detect_sub, after the distance but before the compare:
                    # skip that first check, which mixes the old positions with the new ones
                    h.wait(10)
                    mark = g.log_mark()
                    h.wait(80)
                    detected = g.st(ST_DETECTION) > 9000
                    speed = g.gsv(GS_SPEED)
                    results.append((label, level, engine, thr, depth, scope, night, d, speed, detected,
                                    g.log_since(mark)))
        h.cmd("debug b all")
    finally:
        g.close()
    check_detection(results, pcs)


def isqrt(n):
    """The game's square root (0x16AA0 area, isqrt): a bisection that can end a little off the true root."""
    lo, hi = 0, min(n, 88000)
    while True:
        while True:
            result = (hi + lo) // 2
            if n >= result * result:
                break
            hi = result - 1
        lo = result + 1
        if lo * lo >= n:
            return result


def check_detection(results, pcs):
    total, skipped = [0, 0], [0]
    for label in dict.fromkeys(r[0] for r in results):
        rows = [r for r in results if r[0] == label]
        lines, bad = [], 0
        for (_, level, engine, thr, depth, scope, night, d, speed, detected, log) in rows:
            for body in re.split(r"(?=^  D0 )", log, flags=re.M)[1:]:
                pc = re.search(r"^([0-9a-f]{8}) [0-9a-f]{4} ", body, re.M)
                kind = pcs.get(pc.group(1)) if pc else None
                m = re.findall(r"^[0-9A-Fa-f]{6,8}: ([0-9a-f ]{11})", body, re.M)
                if not kind or len(m) < 6:
                    skipped[0] += 1                              # a dump cut short at the end of a trial
                    continue
                m = m[:6]
                d0 = int(re.search(r"D0 ([0-9A-Fa-f]{8})", body).group(1), 16)
                depth = struct.unpack(">i", bytes.fromhex(m[2].replace(" ", "")))[0]
                thr, engine, level = (struct.unpack(">b", bytes.fromhex(v[:2]))[0] for v in m[3:6])
                sx, sy = struct.unpack(">hh", bytes.fromhex(m[0].replace(" ", "")))
                px, py = struct.unpack(">hh", bytes.fromhex(m[1].replace(" ", "")))
                hd = isqrt((px - sx) ** 2 + (py - sy) ** 2)
                if kind == "SOUND":
                    d3 = isqrt(hd * hd + (depth // 10) ** 2)
                    base = abs(thr) * [1, 0, 2][engine] * 62 + level * 20
                    ok = any((r + base) * 4500 // d3 == d0 for r in range(101))
                    lines.append(("sound", hd, d0, d0 >= 780))
                else:
                    vis = 200 if 2000 < depth <= 5000 and scope else 0
                    if depth <= 2000:
                        vis = (2000 - depth) // 7 + 200
                    ok = any(((r + speed // 28 + vis + level * 20) * 2500 // hd) // (2 if night else 1) == d0
                             for r in range(151))
                    lines.append(("sight", hd, d0, d0 >= 900))
                bad += not ok
                if not ok:
                    say("    off: %s score %d, ship %s sub %s, horizontal %d, speed %d" % (kind, d0, (px, py), (sx, sy), hd, speed))
        say("%-30s %d samples, %d off the formula" % (label, len(lines), bad))
        total[0] += len(lines)
        total[1] += bad
        for kind in ("sound", "sight"):
            for d in sorted(set(l[1] // 100 * 100 for l in lines if l[0] == kind)):
                s = [l for l in lines if l[0] == kind and l[1] // 100 * 100 == d]
                say("    %s at %4d-%4d: scores %s, over the threshold %d of %d"
                    % (kind, d, d + 99, sorted(l[2] for l in s), sum(l[3] for l in s), len(s)))
        say("    detected after the pass: %s" % ["%d:%s" % (r[7], "y" if r[9] else "n") for r in rows])
    check("detection", total[0] > 150 and total[1] == 0,
          "%d sound and sight scores logged, %d off the formulas (%d incomplete dumps skipped)"
          % (total[0], total[1], skipped[0]))


def exp_save(args):
    g = Game(args, files=["GAME3", "GAME5"])
    h = g.h
    try:
        game = os.path.join(g.work, "C", "GATO")
        before = open(os.path.join(game, "GAME2"), "rb").read()
        h.cmd("pause")
        g.place_sub(111111, 122222, 4500, 0)
        h.write("l", g.gs + GS_FUEL, 234567)
        h.write("l", g.gs + GS_TORPEDOES, 13)
        h.cmd("resume")
        h.wait(60)
        h.menu(90, 39)                       # File > Game 2
        h.click(400, 112, 300)               # Save
        h.park()
        after = open(os.path.join(game, "GAME2"), "rb").read()
        saved = struct.unpack(">ii", after[GS_X:GS_X + 8]), struct.unpack(">i", after[0x446:0x44A])[0], \
            struct.unpack(">i", after[0x1D2:0x1D6])[0]
        say("Save to Game 2: file %s (%d bytes), position %s, fuel %d, torpedoes %d"
            % ("changed" if after != before else "unchanged", len(after), *saved))
        h.cmd("pause")
        g.place_sub(50000, 50000, 9000, 0)
        h.write("l", g.gs + GS_FUEL, 1000)
        h.write("l", g.gs + GS_TORPEDOES, 1)
        h.cmd("resume")
        h.wait(60)
        h.menu(90, 39)
        h.click(232, 112, 600)               # Load
        h.park()
        say("Load Game 2: position %s, fuel %d, torpedoes %d"
            % (g.sub_xy(), g.gsv(GS_FUEL), g.gsv(GS_TORPEDOES)))
        check("save and load", g.sub_xy() == (111111, 122222) and g.gsv(GS_FUEL) == 234567
              and g.gsv(GS_TORPEDOES) == 13, "Game 2 saved and loaded back")
        g.shot("save_loaded")
        h.menu(90, 63)                       # File > Game 5, whose file was deleted
        h.click(400, 112, 300)               # Save
        h.park()
        path = os.path.join(game, "GAME5")
        say("Save to Game 5 with no GAME5: %s" % ("GAME5 created, %d bytes, %s GAME2's contents"
                                                   % (os.path.getsize(path), "same as" if open(path, "rb").read()
                                                      == open(os.path.join(game, "GAME2"), "rb").read() else "not")
                                                   if os.path.exists(path) else "no file"))
        h.cmd("pause")
        g.place_sub(50000, 50000, 9000, 0)
        h.write("l", g.gs + GS_FUEL, 1000)
        h.cmd("resume")
        h.wait(60)
        h.menu(90, 47)                       # File > Game 3, whose file was deleted
        h.click(232, 112, 600)               # Load
        h.park()
        g.shot("load_missing")
        path = os.path.join(game, "GAME3")
        say("Load Game 3 with no GAME3: %s; position %s, fuel %d, sub status %d"
            % ("GAME3 created, %d bytes" % os.path.getsize(path) if os.path.exists(path) else "no file",
               g.sub_xy(), g.gsv(GS_FUEL), g.st(ST_AFLOAT, ">B")))
        five = os.path.join(game, "GAME5")
        check("empty slots", os.path.exists(five) and os.path.getsize(five) == 3982 and os.path.exists(path)
              and os.path.getsize(path) == 0 and g.sub_xy() == (50000, 50000) and g.gsv(GS_FUEL) == 1000,
              "Save to a missing GAME5 creates it; Load from a missing GAME3 leaves a 0-byte file and changes nothing")
    finally:
        g.close()


def exp_resupply(args):
    """Come alongside the sub tender low on fuel, battery and torpedoes, damaged, with three tubes holding mines."""
    g = Game(args)
    h = g.h
    try:
        g.any_mission()
        g.shot("resupply_start")
        h.cmd("pause")
        g.kill_ships()
        h.write("l", g.gs + GS_FUEL, 100000)
        h.write("l", g.gs + GS_BATTERY, 300000)
        h.write("l", g.gs + GS_TORPEDOES, 5)
        h.write("b", h.g(G_STATUS) + ST_DAMAGED + 2, 1)          # radar
        h.write("b", h.g(G_STATUS) + ST_DAMAGED + 9, 1)          # fuel tank
        h.write("l", h.g(G_HULL_DAMAGE), 13)
        tx, ty = g.ship_xy(0)
        g.place_sub(tx + 40000, ty, 0, 0)
        h.cmd("resume")
        g.load_mines((1, 2, 3))
        tubes = sum(h.mem(g.gs + GS_TUBES + k * TUBE + 1, 1)[0] for k in range(1, 11))
        before = dict(mines=g.gsv(GS_MINES, ">B"), tubes=tubes)
        g.key("p", 120)
        h.cmd("pause")
        tx, ty = g.ship_xy(0)
        course = g.gsv(GS_SHIPS + SHIP_COURSE)
        heading = (course + 9000) % 36000                         # 90 degrees off the tender's course
        g.place_sub(tx + 9000, ty, heading, 0)                   # 900 (map units / 10) east of it
        h.cmd("resume")
        frames = g.until(lambda: g.gsv(GS_FUEL) == 400000 and g.gsv(GS_BATTERY) == 1000000, 6000, step=30)
        h.wait(200)
        g.shot("resupply_loadout")
        after = dict(fuel=g.gsv(GS_FUEL), battery=g.gsv(GS_BATTERY), damaged=g.damaged(),
                     hull=struct.unpack(">i", h.mem(h.g(G_HULL_DAMAGE), 4))[0])
        h.click(383, 112, 15)                                    # 19:10
        h.click(267, 128, 60)                                    # OK
        h.park()
        loaded = g.until(lambda: g.gsv(GS_TORPEDOES) == 19, 3000, step=30)
        tubes = sum(h.mem(g.gs + GS_TUBES + k * TUBE + 1, 1)[0] for k in range(1, 11))
        mines = g.gsv(GS_MINES, ">B")
        say("tender course %d, sub heading %d: resupply after %d frames: %s" % (course, heading, frames, after))
        say("before: %d mines in store, %d tubes holding mines; after 19:10: %d torpedoes (loaded within %d frames),"
            " %d mines in store, %d tubes still holding mines" % (before["mines"], before["tubes"],
                                                                  g.gsv(GS_TORPEDOES), loaded, mines, tubes))
        check("resupply", after["fuel"] == 400000 and after["battery"] == 1000000 and not after["damaged"]
              and after["hull"] == 0 and g.gsv(GS_TORPEDOES) == 19,
              "90 deg off the tender's course: refuelled, recharged, repaired, 19 torpedoes")
        check("mines kept", mines == 10 and tubes == 3,
              "loadout gives %d mines in store while %d tubes still hold theirs: %d mines in all"
              % (mines, tubes, mines + tubes))
    finally:
        g.close()


def exp_radio(args):
    """Special > Radio for help with the tender far away: where it goes, how fast, and the resupply."""
    g = Game(args)
    h = g.h
    try:
        g.any_mission()
        h.cmd("pause")
        g.kill_ships()
        h.write("l", g.gs + GS_FUEL, 100000)
        x, y = 120000, 160000                                    # quadrant 3, open water
        g.place_sub(x, y, 0, 0)
        h.cmd("resume")
        g.rapid_sub()
        def rate():
            """Map units a frame along the tender's path (it may be turning), over 1,200 frames."""
            p, v0, length = g.ship_xy(0), h.vbl(), 0
            for _ in range(60):
                h.wait(20)
                q = g.ship_xy(0)
                length += ((q[0] - p[0]) ** 2 + (q[1] - p[1]) ** 2) ** 0.5
                p = q
            return length / (h.vbl() - v0)
        route = rate()
        slot = g.ship(0)
        h.write("b", slot, 5)                                    # so that waypoint 0 shows when the call is through
        h.menu(448, 31)                                          # Special > Radio for help
        h.fast(600)                                              # the MAYDAY in Morse
        g.shot("radio_for_help")
        for _ in range(20):                                      # a key cuts the Morse short; it can be missed
            h.type(" ")
            h.wait(120)
            if h.mem(slot, 1)[0] == 0:
                break
        h.park()
        meet = struct.unpack(">i", h.mem(slot + WAYPOINT_X, 4))[0], struct.unpack(">i", h.mem(slot + WAYPOINT_Y, 4))[0]
        nxt = h.mem(slot, 1)[0]
        h.wait(600)                                              # let it turn towards the sub
        called = rate()
        t3 = g.ship_xy(0)
        dist = int(((t3[0] - x) ** 2 + (t3[1] - y) ** 2) ** 0.5)
        frames = g.until(lambda: g.gsv(GS_FUEL) == 400000, 60000, step=200)
        h.wait(200)
        g.shot("radio_resupply")
        tx, ty = g.ship_xy(0)
        h.click(267, 128, 60)                                    # loadout: OK
        h.park()
        h.wait(200)
        after = h.mem(slot, 1)[0]
        say("tender on its route: %.1f map units a frame; after the call %.1f (Rapid Sub on both times)"
            % (route, called))
        say("meeting point %s = sub - (%d, %d); next waypoint %d; %d map units away" %
            (meet, x - meet[0], y - meet[1], nxt, dist))
        say("resupplied after %d frames with the tender %d map units from the sub; next waypoint afterwards %d"
            % (frames, int(((tx - x) ** 2 + (ty - y) ** 2) ** 0.5), after))
        check("radio for help", meet == (x - 1800, y - 1800) and nxt == 0 and 1.6 < called / route < 2.4
              and g.gsv(GS_FUEL) == 400000 and after == 1,
              "tender sent to (sub - 1800, sub - 1800) at %.1fx its speed; resupplied; back on its route" %
              (called / route))
    finally:
        g.close()


def exp_timeout(args):
    """Mission 2 (Rescue, limit 45): let the clock run out, then reach the shoal anyway."""
    t = Terrain()
    g = Game(args, mission=2)
    h = g.h
    try:
        g.new_mission()
        hd = g.header()
        limit = hd["hours"] * 3600
        h.write("l", h.g(G_PROGRESS) + PR_CLOCK, limit - 120)
        g.until(lambda: g.pr(PR_CLOCK) > limit, 1200, step=20, turbo=False)
        h.wait(150)
        g.shot("time_expired")
        g.ok()
        h.cmd("mouse abs 200 5")                                 # show the Reports menu
        h.wait(150)
        g.shot("time_expired_reports")
        h.park()
        x, y, heading = find_spot(t, hd["quadrant"], "shoal")
        h.cmd("pause")
        g.kill_ships()
        g.place_sub(x, y, heading, 0)
        h.cmd("resume")
        g.engine("d")
        g.throttle("r")
        g.until(lambda: g.st(ST_AGROUND, ">B") == 1, 3000, step=20, turbo=False)
        h.wait(600)
        task = g.pr(PR_TASK, ">B")
        say("clock %d frames past a limit of %d; on the shoal of quadrant %d: task_done %d"
            % (g.pr(PR_CLOCK), limit, hd["quadrant"], task))
        check("time limit", task == 0 and g.pr(PR_CLOCK) > limit,
              "after \"Your mission time has expired.\" the rescue no longer counts")
    finally:
        g.close()


def exp_oxygen(args):
    """At 50 ft with little oxygen: once with an amount that ends exactly on 0, once one more."""
    g = Game(args)
    h = g.h
    try:
        h.cmd("pause")
        g.place_sub(120000, 160000, 0, 5000)
        h.write("b", g.gs + GS_ENGINE, 1)
        h.write("l", g.gs + GS_OXYGEN, 9000)
        h.cmd("resume")
        h.wait(120)
        g.shot("oxygen_low")
        g.until(lambda: g.gsv(GS_OXYGEN) <= 0, 20000, step=60)
        h.turbo(True)
        h.wait(3000)
        h.turbo(False)
        zero = g.gsv(GS_OXYGEN), g.st(ST_AFLOAT, ">B")
        say("from 9,000 at 50 ft: oxygen %d and sub status %d after 3,000 more frames" % zero)
        check("oxygen at 0", zero == (0, 3), "oxygen that lands exactly on 0 never runs out: the sub lives on")
        h.write("l", g.gs + GS_OXYGEN, 9001)
        frames = g.until(lambda: g.st(ST_AFLOAT, ">B") == 0, 20000, step=30)
        h.wait(150)
        g.shot("oxygen_expired")
        g.ok(200)
        g.shot("oxygen_new_game")
        h.click(271, 112, 300)                                   # OK
        g.shot("oxygen_loadout")
        h.click(267, 128, 120)
        h.park()
        say("from 9,001: lost after %d frames; after OK: sub at %s, oxygen %d, afloat %d"
            % (frames, g.sub_xy(), g.gsv(GS_OXYGEN), g.st(ST_AFLOAT, ">B")))
        check("oxygen", g.st(ST_AFLOAT, ">B") == 3 and g.sub_xy() == (91500, 114000),
              "lost for lack of oxygen; OK on \"Start a New Game?\" reloads GAME0")
    finally:
        g.close()


def exp_speed(args):
    """Throttle 1 on the battery (target speed 247), at normal speed and under Rapid Sub: sample the speed."""
    g = Game(args)
    h = g.h
    try:
        got = {}
        for label in ("normal", "Rapid Sub"):
            h.cmd("pause")
            g.place_sub(120000, 160000, 0, 0)
            h.write("l", g.gs + GS_BATTERY, 900000)
            h.cmd("resume")
            if label == "Rapid Sub":
                g.rapid_sub()
            g.engine("b")
            g.throttle("e")
            h.wait(600)
            v = []
            for _ in range(120):
                h.wait(5)
                v.append(g.gsv(GS_SPEED))
            shown = sorted(set(int(s / 100) for s in v))          # the readout: C division, towards zero
            got[label] = (min(v), max(v), sum(v) / len(v), shown)
            say("%s, throttle 1 on the battery: speed %d..%d, mean %.0f (target 247); readout shows %s"
                % ((label,) + got[label]))
            g.throttle("w")
            if label == "Rapid Sub":
                g.rapid_sub()
        n, r = got["normal"], got["Rapid Sub"]
        check("speed overshoot", 150 < n[2] < 350 and n[1] - n[0] < 200 and r[0] < 0 and abs(r[2]) < 150,
              "throttle 1: speed %d..%d normally, %d..%d (mean %.0f, readout %s) under Rapid Sub"
              % (n[0], n[1], r[0], r[1], r[2], r[3]))
    finally:
        g.close()

def exp_levels(args):
    """Torpedo damage at levels 0, 5 and 9, and the gunfire range at levels 1, 5 and 9."""
    g = Game(args)
    h = g.h
    try:
        x, y = 120000, 160000
        tube = g.gs + GS_TUBES + TUBE

        def shot(level, cls, delay):
            """Fire tube 1 at ship 1, 800 ahead and coming head-on; return the damage (0 = a miss). Each shot starts
            from the saved mission state, from 45 ft, so a ship the torpedo misses passes overhead without a
            collision, and the target gets 127 hit points so that it never sinks."""
            g.any_mission()
            h.cmd("pause")
            g.kill_ships()
            h.write("b", h.g(G_STATUS) + ST_LEVEL, level)
            h.write("l", h.g(G_STATUS) + ST_DETECTION, 0)
            g.place_sub(x, y, 0, 4500)
            h.write("b", g.gs + 0x1D1, 1)                        # bow doors open
            h.write("b", g.gs + GS_ENGINE, 1)
            h.write("b", g.gs + GS_THROTTLE, 0)
            h.write("l", g.gs + GS_SPEED, 0)
            g.place_ship(1, x, y - 8000, cls=cls, course=18000)
            h.write("b", g.ship(1) + SHIP_HP, 127)
            h.cmd("resume")
            h.wait(delay)                                        # each shot from a restored state is otherwise the same
            if not g.press("1", lambda: h.mem(tube, 1)[0] == 1):
                say("tube 1 did not fire")
            g.until(lambda: h.mem(tube, 1)[0] == 0 or g.gsv(GS_SHIPS + SHIP_SIZE + SHIP_HP, ">b") < 127, 4000, step=10)
            return 127 - g.gsv(GS_SHIPS + SHIP_SIZE + SHIP_HP, ">b")

        damage = {}
        for level in (0, 5, 9):
            for cls in (0, 1):
                damage[level, cls] = [shot(level, cls, delay) for delay in (1, 23, 47)]
        for (level, cls), d in sorted(damage.items()):
            hp = (37, 45)[cls]
            say("level %d, %s (%d hit points): damage per hit %s: %s" % (level, ("PT boat", "destroyer")[cls], hp, d,
                "every hit sinks it" if min(d) >= hp else "%d of %d hits would leave it afloat"
                % (sum(x < hp for x in d), len(d))))
        # 0 is a miss; a hit does (51 - distance, distance at most 50) + (9 - level) x 5
        hits = {lv: [x for (L, _), d in damage.items() if L == lv for x in d if x] for lv in (0, 5, 9)}
        ok = all(len(v) >= 3 and all(1 + (9 - lv) * 5 <= x <= 51 + (9 - lv) * 5 for x in v) for lv, v in hits.items())
        check("torpedo damage", ok and all(x >= 45 for x in hits[0]),
              "per hit (0 = a miss): level 0 %s, level 5 %s, level 9 %s (PT boat 37, destroyer 45 hit points)"
              % tuple(sorted(sum((d for (lv, _), d in damage.items() if lv == L), [])) for L in (0, 5, 9)))

        # gunfire range: the distance of a destroyer's first attack attempt on a stopped, surfaced sub
        ship_at = g.ship(1) + SHIP_X10
        open(os.path.join(g.work, "atk.txt"), "w").write("m $%x-$%x\n" % (ship_at, ship_at + 4))
        h.cmd("debug b pc = $%x :trace :quiet :print ATTACK :file atk.txt" % h.g(ATTACK))
        first = {}
        for level in (1, 5, 9):
            h.cmd("pause")
            g.kill_ships()
            h.write("b", h.g(G_STATUS) + ST_LEVEL, level)
            g.place_sub(x, y, 0, 0)
            g.place_ship(1, x + 40000, y, cls=1, course=27000)
            h.write("l", h.g(G_STATUS) + ST_DETECTION, 18000)
            h.write("l", h.g(G_STATUS) + ST_LAST_X, x // 10, y // 10, 0)
            h.write("l", h.g(G_STATUS) + ST_ATTACK, 0)
            mark = g.log_mark()
            h.cmd("resume")
            g.until(lambda: "ATTACK" in g.log_since(mark) or abs(g.ship_xy(1)[0] - x) < 3000, 30000, step=20)
            h.cmd("pause")
            m = re.search(r"^[0-9A-Fa-f]{6,8}: ([0-9a-f ]{11})", g.log_since(mark), re.M)
            if m:
                sx, sy = struct.unpack(">hh", bytes.fromhex(m.group(1).replace(" ", "")))
                first[level] = isqrt((sx - x // 10) ** 2 + (sy - y // 10) ** 2)
            g.kill_ships()
            h.cmd("resume")
        h.cmd("debug b all")
        say("first attack attempt at %s (map units / 10); the code's range is 500 + 250 x level: %s"
            % (first, {L: 500 + 250 * L for L in first}))
        check("gunfire range", len(first) == 3 and all(500 + 250 * L - 80 < d < 500 + 250 * L for L, d in first.items()),
              "first attack at %s, against 500 + 250 x level" % first)
    finally:
        g.close()


EXPERIMENTS = {"shoal": exp_shoal, "rescue": exp_rescue, "mine": exp_mine, "attack": exp_attack,
               "detect": exp_detect, "save": exp_save,
               "resupply": exp_resupply, "radio": exp_radio, "timeout": exp_timeout, "oxygen": exp_oxygen,
               "speed": exp_speed, "levels": exp_levels}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("which", nargs="*", help=" ".join(EXPERIMENTS))
    ap.add_argument("--hatari", default=hc.HATARI)
    ap.add_argument("--tos", default=hc.TOS)
    ap.add_argument("--shots", help="copy the screenshots to this folder")
    ap.add_argument("--keep", action="store_true", help="keep the work folder")
    ap.add_argument("--no-turbo", dest="turbo", action="store_false",
                    help="run at the emulated machine's real speed instead of as fast as possible")
    ap.add_argument("--jobs", type=int, default=1, help="experiments to run at once, each in its own emulator")
    args = ap.parse_args()
    unknown = set(args.which) - set(EXPERIMENTS)
    if unknown:
        ap.error("unknown experiment %s" % ", ".join(sorted(unknown)))
    run(args, args.which or list(EXPERIMENTS))
    sys.exit(1 if FAILED else 0)


def run(args, names):
    """Run the named experiments, in one emulator or in args.jobs at once; returns the failed checks."""
    if getattr(args, "jobs", 1) > 1:
        return run_parallel(args, names)
    if not hasattr(args, "turbo"):
        args.turbo = True
    try:
        for name in names:
            say("== %s" % name)
            EXPERIMENTS[name](args)
    finally:
        Game.finish(args)
    return FAILED


def run_parallel(args, names):
    """One child process (and emulator) per group of experiments; their output is printed in order."""
    import concurrent.futures
    groups = [names[i::args.jobs] for i in range(args.jobs) if names[i::args.jobs]]
    flags = ["--hatari", args.hatari, "--tos", args.tos] + (["--keep"] if args.keep else []) + \
        ([] if getattr(args, "turbo", True) else ["--no-turbo"]) + (["--shots", args.shots] if args.shots else [])

    def child(group):
        r = subprocess.run([sys.executable, "-I", os.path.abspath(__file__)] + flags + group,
                           capture_output=True, text=True)
        if r.returncode and "Traceback" in r.stderr:
            # a crash: show it, and count it as a failure of the experiments that did not report
            return r.stdout + "FAIL  %-16s %s\n" % ("crashed", r.stderr.strip().splitlines()[-1])
        return r.stdout
    with concurrent.futures.ThreadPoolExecutor(len(groups)) as pool:
        for out in pool.map(child, groups):
            print(out, end="", flush=True)
            FAILED.extend(re.findall(r"^FAIL  (.*?)\s{2,}", out, re.M))
    return FAILED


if __name__ == "__main__":
    main()
