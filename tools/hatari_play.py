#!/usr/bin/env python3
"""Play-throughs and measurements in Hatari, beyond hatari_check.py's checks.

    python3 tools/hatari_play.py [--shots DIR] [shoal] [rescue] [mine] [attack] [detect] [save]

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
CHARGE_MISS = 0x164A4         # ship_move: cmpi.l #300,D0, D0 = the depth charge's miss distance
# g_status fields
ST_ALARM, ST_DETECTION, ST_ATTACK, ST_LAST_X, ST_LAST_Y, ST_LAST_DEPTH = 0, 4, 8, 0xC, 0x10, 0x14
ST_DAYTIME, ST_TIME_SCALE, ST_LEVEL, ST_AGROUND, ST_AFLOAT, ST_DAMAGED = 0x1E, 0x21, 0x22, 0x24, 0x25, 0x26
# g_progress fields
PR_CLOCK, PR_DESTROY, PR_RESCUE, PR_MINE, PR_COUNT, PR_TASK = 0, 4, 8, 0xC, 0x10, 0x18
# GameState
GS_MINES, GS_LAID, GS_TUBES, TUBE = 0x0F2, 0x13C, 0x1D6, 0x26
GS_ACCOMPLISHED = 0x5BD
GS_FUEL = 0x446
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
    """A booted copy of the game and its GameState."""

    def __init__(self, args, mission=None, files=None):
        self.args = args
        self.work = tempfile.mkdtemp(prefix="gatop_")
        open(os.path.join(self.work, "empty.cfg"), "w").close()
        game = os.path.join(self.work, "C", "GATO")
        shutil.copytree(os.path.join(hc.ROOT, "extracted", "GATO"), game)
        if mission:
            self.only_mission(os.path.join(game, "M"), mission)
        for name in files or ():
            os.remove(os.path.join(game, name))
        self.mission = mission
        h = self.h = hc.Hatari(self.work, args.hatari, args.tos)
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

    def only_mission(self, m, n):
        run = [sys.executable, "-I", os.path.join(hc.TOOLS, "gato_mission.py"), m]
        js = os.path.join(self.work, "m.json")
        subprocess.run(run + ["--mission", str(n), "--export", js], check=True, stdout=subprocess.DEVNULL)
        for k in range(1, 16):
            subprocess.run(run + ["--mission", str(k), "--import", js, "-o", m + ".new"], check=True,
                           stdout=subprocess.DEVNULL)
            os.replace(m + ".new", m)

    def close(self):
        self.h.quit()
        if not self.args.keep:
            shutil.rmtree(self.work)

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

    def ok(self, wait=60):
        """Close an alert box (OK is the default button) with Return."""
        self.h.cmd("key 28 tap")
        self.h.wait(wait)

    def new_mission(self):
        h = self.h
        h.menu(370, 15)                      # Mission > New Mission
        h.fast(6000)                         # the orders in Morse
        self.shot("orders")
        h.type(" ")
        h.wait(120)
        h.park()
        return self.orders()

    def any_mission(self):
        """Start a mission so that ship_move and ship_detect_sub run (GAME0 has none); close a Mine loadout."""
        self.new_mission()
        if self.header()["category"] == 3:
            self.h.click(267, 128, 60)
            self.h.park()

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
        if turbo:
            h.cmd("turbo on")
        try:
            while used < frames:
                h.wait(step)
                used += step
                if test():
                    break
        finally:
            if turbo:
                h.cmd("turbo off")
                h.wait(3)
        return used

    def log_mark(self):
        return len(self.h.log())

    def log_since(self, mark):
        return self.h.log()[mark:]


def say(*a):
    print(*a, flush=True)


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
            h.cmd("turbo on")
            for _ in range(60):
                h.wait(100)
                sx, sy = g.ship_xy(1)
                kind = t.kind(sx, sy)
                on_land |= kind == "land"
                track.append((chart(sx, sy), g.gsv(GS_SHIPS + SHIP_SIZE + SHIP_COURSE) // 100, kind))
            h.cmd("turbo off")
            d0 = [int(v, 16) & 0xFFFF for v in re.findall(r"D0 ([0-9A-Fa-f]{8})", g.log_since(mark))]
            courses = sorted(set((v + 180) % 360 for v in d0))
            away = (90 if side == "east" else 270)
            say("%s shoal, chart (%d,%d): ship_move steers it to %s deg (away from the island would be about %d);"
                " track %s; %s" % (side, ex, ey, courses, away,
                                   " ".join("%s/%d/%s" % (p, c, k[0]) for p, c, k in track[::6]),
                                   "crossed onto land" if on_land else "never on land"))
            g.shot("shoal_%s" % side)
        h.cmd("debug b all")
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
        g.ok()
        say("crossed into quadrant 7 after %d frames: accomplished %d; destroy/rescue/mine done %d/%d/%d"
            % (frames, g.gsv(GS_ACCOMPLISHED, ">B"), g.pr(PR_DESTROY), g.pr(PR_RESCUE), g.pr(PR_MINE)))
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
        g.key("m", 120)                      # map and mine-control screen
        for k in range(1, 9):
            h.click(49 + 37 * ((k - 1) % 5), 100 if k <= 5 else 113, 30)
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
            for _ in range(40):
                h.wait(30)
                seen.append((g.st(ST_LAST_DEPTH), g.ship_xy(1)))
            log = g.log_since(mark)
            assert g.st(ST_AFLOAT, ">B") == 3, "sub lost"
            misses = [int(re.findall(r"D0 ([0-9A-Fa-f]{8})", chunk)[-1], 16) for chunk in log.split("CHARGE")[:-1]]
            say("level %d, %s: sub at %d, last known depth %d -> %s; charges with miss %s; damage_system called"
                " %d times, damaged %s" % (level, label, depth, last_depth, sorted(set(s[0] for s in seen)), misses,
                                 log.count("DAMAGE"), g.damaged()))
        for level in (5, 0):
            charges(level, 4500, 4500, "at the last known depth")
            charges(level, 4500 + 1500, 4500, "15 ft below it")
            charges(level, 4500 + 1300, 4500, "13 ft below it")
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
        h.cmd("debug b pc = $%x :trace :quiet :print SOUND :file snd.txt" % h.g(SOUND_SCORE))
        h.cmd("debug b pc = $%x :trace :quiet :print SIGHT :file snd.txt" % h.g(SIGHT_SCORE))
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
                    mark = g.log_mark()
                    h.cmd("resume")
                    h.wait(90)
                    detected = g.st(ST_DETECTION) > 9000
                    speed = g.gsv(GS_SPEED)
                    results.append((label, level, engine, thr, depth, scope, night, d, speed, detected,
                                    g.log_since(mark)))
        h.cmd("debug b all")
    finally:
        g.close()
    check_detection(results)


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


def check_detection(results):
    for label in dict.fromkeys(r[0] for r in results):
        rows = [r for r in results if r[0] == label]
        lines, bad = [], 0
        for (_, level, engine, thr, depth, scope, night, d, speed, detected, log) in rows:
            for body, kind in re.findall(r"(.*?)(SOUND|SIGHT)", log, re.S):
                d0 = int(re.search(r"D0 ([0-9A-Fa-f]{8})", body).group(1), 16)
                m = re.findall(r"^[0-9A-Fa-f]{6,8}: ([0-9a-f ]{11})", body, re.M)
                if len(m) < 6:
                    continue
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
        for kind in ("sound", "sight"):
            for d in sorted(set(l[1] // 100 * 100 for l in lines if l[0] == kind)):
                s = [l for l in lines if l[0] == kind and l[1] // 100 * 100 == d]
                say("    %s at %4d-%4d: scores %s, over the threshold %d of %d"
                    % (kind, d, d + 99, sorted(l[2] for l in s), sum(l[3] for l in s), len(s)))
        say("    detected after the pass: %s" % ["%d:%s" % (r[7], "y" if r[9] else "n") for r in rows])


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
    finally:
        g.close()


EXPERIMENTS = {"shoal": exp_shoal, "rescue": exp_rescue, "mine": exp_mine, "attack": exp_attack,
               "detect": exp_detect, "save": exp_save}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("which", nargs="*", help=" ".join(EXPERIMENTS))
    ap.add_argument("--hatari", default=hc.HATARI)
    ap.add_argument("--tos", default=hc.TOS)
    ap.add_argument("--shots", help="copy the screenshots to this folder")
    ap.add_argument("--keep", action="store_true", help="keep the work folders")
    args = ap.parse_args()
    unknown = set(args.which) - set(EXPERIMENTS)
    if unknown:
        ap.error("unknown experiment %s" % ", ".join(sorted(unknown)))
    for name in args.which or EXPERIMENTS:
        say("== %s" % name)
        EXPERIMENTS[name](args)


if __name__ == "__main__":
    main()
