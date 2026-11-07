#!/usr/bin/env python3
"""Write a Markdown page and a map for each of Gato's 20 missions, plus an index.

    python3 tools/gato_mission_docs.py [extracted/GATO] [missions]

Everything comes from the game's own files and the rules in MECHANICS.md: the
orders, category, target quadrant, time byte and enemy routes from M, the
islands and shallows from the map picture P.1 (the game's terrain map), and
the sub tender's route and the sub's start from the code (init_tender, GAME0).

Map coordinates: X grows east, Y grows south, 50,000 map units to a quadrant.
Quadrant = (3 - Y // 50000) * 5 + X // 50000 + 1, so quadrant 1 is the
bottom-left (south-west) corner, as on the game's patrol area chart.
"""
import math
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gato_dump  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
Q = 50000
W, H = 5 * Q, 4 * Q
SUB_START = (91500, 114000)                      # GAME0
TENDER = [(4362, 147870), (63976, 198750), (90875, 201930), (95237, 152640), (23264, 103350),
          (1454, 104940), (1454, 138330)]        # init_tender, looping back to the first
ALLIED = {1, 2, 6, 7}
TENDER_ALERT = 20000                             # an enemy this close to the tender alerts the fleet
CLASS = {  # own speed, hit points, attacks by default (Aggressive in Ship Settings)
    "PT Boat": (30, 37, True), "Destroyer": (35, 45, True), "Freighter": (20, 43, False),
    "Troop Carrier": (20, 41, False), "Tanker": (20, 39, False)}
COLOURS = {"PT Boat": "#c0392b", "Destroyer": "#7d3c98", "Freighter": "#1f618d",
           "Troop Carrier": "#d35400", "Tanker": "#1e8449"}
S = 0.002                                        # map units to SVG units: 500 x 400
DIESEL_PER_S = 233                               # map units a second, diesels at flank, 60 Hz (MECHANICS.md, Timing)
RAPID_PER_S = 38 * 60
TITLES = {
    1: "Mine quadrant 20", 2: "Downed pilot", 3: "Convoy to quadrant 19", 4: "Indianapolis",
    5: "Two offensive convoys", 6: "Supply convoy", 7: "Troop carriers", 8: "Nerka",
    9: "PT boat patrols", 10: "Secret cargo", 11: "Troop movement", 12: "Special services agent",
    13: "Spy force", 14: "Mine the shipping lane", 15: "Convoy at all costs", 16: "Fuel depot",
    17: "Bowfin's troop transports", 18: "Razorback", 19: "Enemy offensive", 20: "Vessels to quadrant 19"}
# The ST's missions are the Macintosh version's 1-10 and 21-30 (formats/other-versions.md). The Mac's 11-20 are the
# player's slots for its Mission Creator (other-versions/mac/editor-and-protection.md), shipped filled in.
MAC_OF_ST = {n: n if n <= 10 else n + 10 for n in range(1, 21)}
MAC_TITLES = {
    11: "Lightly escorted convoy", 12: "Downed pilot, 60 minutes", 13: "SJ radar freighters",
    14: "Indianapolis, second version", 15: "Protect the sub tender", 16: "Supply convoy from quadrant 5",
    17: "Troop carriers from quadrant 11", 18: "Survivors in quadrant 18", 19: "Patrol boats",
    20: "Top secret sonar"}
MAC_SUB_START = (75000, 155000)                  # the Macintosh version's Game0


def quadrant(x, y):
    return (3 - y // Q) * 5 + x // Q + 1


def quadrant_origin(q):
    return ((q - 1) % 5) * Q, (3 - (q - 1) // 5) * Q


def compass(dx, dy):
    """Direction of (dx, dy) in map units, Y growing south."""
    a = math.degrees(math.atan2(dx, -dy)) % 360
    return ["north", "north-east", "east", "south-east", "south", "south-west", "west", "north-west"][
        int((a + 22.5) // 45) % 8]


def dist(a, b):
    return math.hypot(a[0] - b[0], a[1] - b[1])


def samples(points, loop_to, step=1000):
    """Points every `step` map units along a route, including the leg back to its loop waypoint."""
    legs = list(zip(points, points[1:]))
    if loop_to is not None and 1 <= loop_to <= len(points) and points[loop_to - 1] != points[-1]:
        legs.append((points[-1], points[loop_to - 1]))
    out = []
    for a, b in legs:
        n = max(1, int(dist(a, b) // step))
        out += [(a[0] + (b[0] - a[0]) * k / n, a[1] + (b[1] - a[1]) * k / n) for k in range(n)]
    return out + [points[-1]]


def terrain_map(path):
    """P.1's colours under the map: (x, y) chart pixel -> 'land' or 'shoal' (water omitted)."""
    neo = open(path, "rb").read()[128:]
    cells = {}
    for y in range(126):
        for x in range(22, 22 + W // 727 + 1):
            o, bit = (70 + y) * 160 + ((248 + x) // 16) * 4, 15 - (248 + x) % 16
            w0, w1 = struct.unpack_from(">HH", neo, o)
            v = ((w0 >> bit) & 1) | (((w1 >> bit) & 1) << 1)
            if v in (0, 2):
                cells[(x, y)] = "land" if v == 0 else "shoal"
    return cells


def cell_rect(x, y):
    """A chart pixel's extent in map units (island_at looks up X // 727 + 22, Y // 1590)."""
    return (x - 22) * 727, y * 1590, 727, 1590


def terrain_runs(cells):
    """Horizontal runs of chart pixels of one kind: ((x, y, length), kind)."""
    out = []
    for y in sorted({c[1] for c in cells}):
        xs = sorted(c[0] for c in cells if c[1] == y)
        start = prev = None
        for x in xs + [None]:
            if start is not None and (x != prev + 1 or cells[(x, y)] != cells[(start, y)]):
                out.append(((start, y, prev - start + 1), cells[(start, y)]))
                start = None
            if x is not None and start is None:
                start = x
            prev = x
    return out


def islands(cells):
    """Connected land-and-shoal areas, each with its land and shoal cells and its quadrant."""
    seen, out = set(), []
    for c in sorted(cells):
        if c in seen:
            continue
        stack, comp = [c], []
        seen.add(c)
        while stack:
            p = stack.pop()
            comp.append(p)
            for d in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
                n = (p[0] + d[0], p[1] + d[1])
                if n in cells and n not in seen:
                    seen.add(n)
                    stack.append(n)
        land = [p for p in comp if cells[p] == "land"]
        if not land:
            continue
        cx = sum(cell_rect(*p)[0] + 363 for p in land) / len(land)
        cy = sum(cell_rect(*p)[1] + 795 for p in land) / len(land)
        out.append(dict(land=land, shoal=[p for p in comp if cells[p] == "shoal"], centre=(cx, cy),
                        quadrant=quadrant(int(cx), int(cy))))
    return out


def load_missions(path):
    d = open(path, "rb").read()
    out = []
    for n in range(len(d) // gato_dump.MISSION_REC):
        r = d[n * gato_dump.MISSION_REC:(n + 1) * gato_dump.MISSION_REC]
        h = gato_dump.header(r[:gato_dump.MISSION_HEADER])
        ships, empty = [], []
        for i in range(h["ships"]):
            s = r[gato_dump.MISSION_HEADER + i * gato_dump.SHIP_SLOT:][:gato_dump.SHIP_SLOT]
            count, loop = s[32], s[33]
            if count == 0:                       # no route: ship_init still takes waypoint 1, junk here
                x1, y1 = struct.unpack(">i", s[38:42])[0], struct.unpack(">i", s[122:126])[0]
                empty.append((i + 1, gato_dump.slot(s)["class"], x1, y1))
                continue
            xs = struct.unpack(">%di" % count, s[38:38 + 4 * count])
            ys = struct.unpack(">%di" % count, s[122:122 + 4 * count])
            pts = list(zip(xs, ys))
            ships.append(dict(slot=i + 1, cls=gato_dump.slot(s)["class"], route=pts, loop=loop,
                              path=samples(pts, loop)))
        out.append(dict(n=n + 1, header=h, ships=ships, empty=empty))
    return out


# ---------------------------------------------------------------- the map

def svg_map(m, cells, isl):
    h = m["header"]
    tq = h["quadrant"]
    e = ['<rect x="0" y="0" width="500" height="400" fill="#dbe9f4"/>']
    for q in range(1, 21):
        x0, y0 = quadrant_origin(q)
        if q in ALLIED:
            e.append('<rect x="%g" y="%g" width="100" height="100" fill="#d5f5e3"/>' % (x0 * S, y0 * S))
        if q == tq:
            e.append('<rect x="%g" y="%g" width="100" height="100" fill="#fcf3cf" stroke="#b7950b" '
                     'stroke-width="2.5"/>' % (x0 * S, y0 * S))
    for (x, y, run), kind in terrain_runs(cells):
        rx, ry, rw, rh = cell_rect(x, y)
        e.append('<rect x="%.2f" y="%.2f" width="%.2f" height="%.2f" fill="%s"/>'
                 % (rx * S, ry * S, rw * run * S + 0.05, rh * S + 0.4, "#5d4e37" if kind == "land" else "#e6b0aa"))
    for q in range(1, 21):
        x0, y0 = quadrant_origin(q)
        e.append('<rect x="%g" y="%g" width="100" height="100" fill="none" stroke="#7f8c8d" stroke-width="0.6"/>'
                 % (x0 * S, y0 * S))
        e.append('<text x="%g" y="%g" font-size="11" fill="#566573">%d</text>' % (x0 * S + 4, y0 * S + 13, q))
    t = " ".join("%.1f,%.1f" % (x * S, y * S) for x, y in TENDER + TENDER[:1])
    e.append('<polyline points="%s" fill="none" stroke="#117a65" stroke-width="1.5" stroke-dasharray="4 3"/>' % t)
    for s in m["ships"]:
        col = COLOURS.get(s["cls"], "#555")
        pts = s["route"]
        e.append('<polyline points="%s" fill="none" stroke="%s" stroke-width="1.8" marker-mid="url(#a%s)"/>'
                 % (" ".join("%.1f,%.1f" % (x * S, y * S) for x, y in pts), col, s["cls"][0]))
        if s["loop"] and 1 <= s["loop"] <= len(pts) and pts[s["loop"] - 1] != pts[-1]:
            a, b = pts[-1], pts[s["loop"] - 1]
            e.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="%s" stroke-width="1.2" '
                     'stroke-dasharray="2 2"/>' % (a[0] * S, a[1] * S, b[0] * S, b[1] * S, col))
        x0, y0 = pts[0][0] * S, pts[0][1] * S
        # ships that start on the same spot get their numbered dots side by side, joined to the spot
        k = sum(1 for o in m["ships"][:s["slot"] - 1] if dist(o["route"][0], pts[0]) < 4000)
        if k:
            e.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="%s" stroke-width="0.8"/>'
                     % (x0, y0, x0 + 11 * k, y0, col))
            x0 += 11 * k
        e.append('<circle cx="%.1f" cy="%.1f" r="5" fill="%s" stroke="#fff" stroke-width="1"/>' % (x0, y0, col))
        e.append('<text x="%.1f" y="%.1f" font-size="7" fill="#fff" text-anchor="middle" font-weight="bold">%d</text>'
                 % (x0, y0 + 2.5, s["slot"]))
    sx, sy = SUB_START[0] * S, SUB_START[1] * S
    e.append('<path d="M%.1f %.1f l6 9 l-12 0 z" fill="#17202a" stroke="#fff" stroke-width="0.8"/>' % (sx, sy - 6))
    markers = "".join(
        '<marker id="a%s" viewBox="0 0 6 6" refX="3" refY="3" markerWidth="5" markerHeight="5" orient="auto">'
        '<path d="M0 0 L6 3 L0 6 z" fill="%s"/></marker>' % (c[0], COLOURS[c]) for c in COLOURS)
    legend, lx = [], 0
    for c in COLOURS:
        if any(s["cls"] == c for s in m["ships"]):
            legend.append('<rect x="%d" y="408" width="10" height="10" fill="%s"/>'
                          '<text x="%d" y="417" font-size="10" fill="#333">%s</text>' % (lx, COLOURS[c], lx + 13, c))
            lx += 20 + 6 * len(c)
    legend.append('<line x1="%d" y1="413" x2="%d" y2="413" stroke="#117a65" stroke-width="1.5" stroke-dasharray="4 3"/>'
                  '<text x="%d" y="417" font-size="10" fill="#333">Sub tender</text>' % (lx, lx + 16, lx + 19))
    lx += 82
    legend.append('<path d="M%d 418 l5 -9 l5 9 z" fill="#17202a"/><text x="%d" y="417" font-size="10" fill="#333">'
                  'Sub start</text>' % (lx, lx + 13))
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="-2 -2 504 424" width="504" font-family="sans-serif">'
            '<defs>%s</defs>%s%s</svg>\n' % (markers, "".join(e), "".join(legend)))


# ---------------------------------------------------------------- analysis

def stationary(s):
    """A ship moves on once within 2,000 map units of its next waypoint: if every waypoint is that close to the
    one before (and the last to the loop waypoint), it never gets under way."""
    pts = s["route"]
    legs = list(zip(pts, pts[1:]))
    if s["loop"] and 1 <= s["loop"] <= len(pts):
        legs.append((pts[-1], pts[s["loop"] - 1]))
    return all(dist(a, b) < 2000 for a, b in legs)


def route_quadrants(s):
    seq = []
    for p in s["path"]:
        q = quadrant(int(p[0]), int(p[1]))
        if 1 <= q <= 20 and (not seq or seq[-1] != q):
            seq.append(q)
    return seq


def nearest(points, target):
    return min(points, key=lambda p: dist(p, target))


def tender_threats(m):
    tp = samples(TENDER, 1)
    out = []
    for s in m["ships"]:
        best = min(((dist(a, b), a) for a in s["path"] for b in tp), key=lambda t: t[0])
        if best[0] < TENDER_ALERT:
            out.append((s, best[0], best[1]))
    return out


def crossing_point(m):
    """Where most ships' routes pass within 10,000 map units of one spot (ties: nearest the sub's start)."""
    best = None
    for s in m["ships"]:
        for p in s["path"][::3]:
            near = [o for o in m["ships"] if min(dist(p, r) for r in o["path"]) < 10000]
            key = (len(near), -dist(p, SUB_START))
            if best is None or key > best[0]:
                best = (key, p, near)
    return best[1], best[2]


def fmt(n):
    return "{:,}".format(int(round(n)))


def minutes(d, per_s):
    return d / per_s / 60


def where(p):
    q = quadrant(int(p[0]), int(p[1]))
    return "(%s, %s), quadrant %d" % (fmt(p[0]), fmt(p[1]), q)


def page(m, isl, all_missions, title=None, up="..", mac_only=False, mac=None):
    """One mission's page. mac_only: a Macintosh mission the ST dropped (its page lives in missions/mac/).
    mac: for an ST mission, the Macintosh version's record of it, to list what the ST changed."""
    n, h, ships = m["n"], m["header"], m["ships"]
    cat, tq, hours, need = h["category"], h["quadrant"], h["hours"], h["required"]
    limit = hours >= 15
    armed = [s for s in ships if CLASS[s["cls"]][2]]
    unarmed = [s for s in ships if not CLASS[s["cls"]][2]]
    counts = {}
    for s in ships:
        counts[s["cls"]] = counts.get(s["cls"], 0) + 1
    tx, ty = quadrant_origin(tq)
    tcentre = (tx + Q / 2, ty + Q / 2)
    to_target = dist(SUB_START, tcentre)
    tisl = [i for i in isl if i["quadrant"] == tq]
    L = []
    L.append("# %s %d: %s\n" % ("Macintosh mission" if mac_only else "Mission", n, title or TITLES[n]))
    L.append("[All missions](%s) · [Mechanics](%s/MECHANICS.md) · [Strategy](%s/STRATEGY.md)\n" % (
        "../README.md" if mac_only else "README.md", up, up))
    if mac_only:
        L.append("**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's "
                 "own missions: Mission › Mission %d opens this slot in the Mac's Mission Creator, and Mission › Play "
                 "my mission… plays it as \"my mission %d\" ([the editor](%s/other-versions/mac/editor-and-protection.md"
                 "#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the "
                 "built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 "
                 "([formats/other-versions.md](%s/formats/other-versions.md#m-the-missions)). The record has the same "
                 "layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub "
                 "starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.\n" % (n - 10, n - 10, up, up))
    L.append("## Orders\n")
    L.append("> %s\n" % " ".join(h["orders"].split()))
    L.append("## The goal\n")
    if cat == "Destroy":
        goal = ("Sink **%d** of the %d enemy ships%s, by torpedo or mine." %
                (need, len(ships), " (all of them)" if need >= len(ships) else ""))
        goal += (" The game counts sunk ships only: it does not check where they go down, so quadrant %d in the "
                 "orders is where the convoy is heading, not a condition." % tq)
    elif cat == "Mine":
        goal = ("Lay **%d mines in quadrant %d**. A mine counts once its fuse has run out and it is live, and only "
                "if it lies in the target quadrant; mines laid elsewhere don't count." % (need, tq))
    else:
        goal = ("Reach the island in **quadrant %d** and run onto its shallows (the shoal round the coast) with the "
                "sub shallower than 15 ft. The game checks the quadrant, the depth and that the sub is on shoal, "
                "nothing else: the enemy ships play no part in it." % tq)
    L.append(goal + " Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete "
             "the mission.\n")
    L.append("| | |\n|---|---|")
    L.append("| Category | %s |" % cat)
    if cat != "Rescue":
        L.append("| Required | %d %s |" % (need, "ships sunk" if cat == "Destroy" else "mines, armed, in quadrant %d" % tq))
    L.append("| Target quadrant | %d |" % tq)
    L.append("| Time limit | %s |" % ("%d units of 3,600 frames: %d minutes at 60 Hz, %d at 50 Hz" %
                                    (hours, hours, round(hours * 1.2)) if limit else
                                    "none (the time byte is %d; only 15 or more is a limit)" % hours))
    L.append("| Enemy ships | %d: %s |" % (len(ships), ", ".join("%d %s%s" % (c, k, "s" if c > 1 else "")
                                                               for k, c in counts.items())))
    L.append("| Who attacks | %s |" % ("%d: the PT boats and destroyers (Aggressive by default)" % len(armed)
                                      if armed else "nobody by default"))
    if mac_only:
        L.append("| Offered | in the Macintosh version only: Play my mission… %d, and Radio new at every level |" % (n - 10))
    else:
        L.append("| Offered | %s |" % ("by New Mission at every level" if n <= 15 else
                                      "by New Mission only at level 6 and above, or Extra Missions"))
    if mac is not None:
        mh, changes = mac["header"], []
        if mh["category"] != h["category"]:
            changes.append("a %s mission" % mh["category"])
        if mh["required"] != h["required"] and h["category"] != "Rescue":
            changes.append("%d ships required" % mh["required"])
        L.append("| Macintosh version | mission %d%s |" % (mac["n"], " (there: " + ", ".join(changes) + ")" if changes
                                                           else ", the same"))
    if cat == "Mine":
        L.append("| Loadout | the dialog comes up when the mission starts: take 19:10 for the most mines |")
    L.append("")
    L.append("## The map\n")
    L.append("![Mission %d map](mission%02d.svg)\n" % (n, n))
    L.append(("North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the "
              "allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the "
              "numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line "
              "is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant "
              "%d, and the green dashed loop is the sub tender's fixed circuit.\n") % quadrant(*SUB_START))
    dirn = compass(tcentre[0] - SUB_START[0], tcentre[1] - SUB_START[1])
    o = []
    if tq in ALLIED:
        o.append("The target quadrant %d is inside the allied area, next to the sub's start." % tq)
    else:
        o.append("Quadrant %d lies %s of the start, about %s map units (%.1f quadrants) to its centre: some %.0f "
                 "minutes on the diesels at flank, or %.1f with Rapid Sub." %
                 (tq, dirn, fmt(to_target), to_target / Q, minutes(to_target, DIESEL_PER_S),
                  minutes(to_target, RAPID_PER_S)))
    if tisl:
        i = tisl[0]
        o.append("It holds an island at about %s, with %d chart pixels of shallows round it." %
                 (where(i["centre"]).split(", quadrant")[0], len(i["shoal"])))
    else:
        o.append("It has no island.")
    starts = sorted({quadrant(*s["route"][0]) for s in ships})
    o.append("The enemy ships start in quadrant%s %s." % ("s" if len(starts) > 1 else "",
                                                          ", ".join(map(str, starts))))
    L.append(" ".join(o) + "\n")
    L.append("| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to |"
             " Closest to the start |")
    L.append("|---:|---|---:|---:|---|---:|---:|---:|")
    for s in ships:
        sp, hp, _ = CLASS[s["cls"]]
        c = nearest(s["path"], SUB_START)
        L.append("| %d | %s | %d | %d | %s | %d | %s | %s (q %d) |" % (
            s["slot"], s["cls"], hp, sp,
            " → ".join(map(str, route_quadrants(s))) + (" (stays put)" if stationary(s) else ""), len(s["route"]),
            "waypoint %d" % s["loop"] if s["loop"] else "–", fmt(dist(c, SUB_START)),
            quadrant(int(c[0]), int(c[1]))))
    L.append("")
    L.append("Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list "
             "when the mission starts, and a class whose names are used up takes a name, and the class, from the "
             "next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).\n")
    for s in ships:
        if stationary(s):
            L.append("**Ship %d never gets under way.** Every waypoint of its route is within 2,000 map units of the "
                     "one before, which counts as arrived, so it keeps turning on the spot at %s until it hunts you "
                     "or flees from you.\n" % (s["slot"], where(s["route"][0])))
    for slot, cls, x1, y1 in m.get("empty", []):
        L.append("**Ship %d (%s) has no route.** Its waypoint count is 0, and `ship_init` places it at waypoint 1 "
                 "anyway, which holds junk: (%s, %s), far outside the 250,000 × 200,000 map. It is left off the map "
                 "above. Nothing can reach it there%s.\n" % (
                     slot, cls, fmt(x1), fmt(y1),
                     ", so with all %d ships required this mission can probably not be won" % h["ships"]
                     if cat == "Destroy" and need >= h["ships"] else ""))
        if mac_only:
            L.append("The Mac's Ship Editor explains how this happens: it writes a ship's slot only when the ship has "
                     "at least one point, so a ship stepped past with Next Ship without a click on the chart keeps "
                     "whatever the slot held before, here a waypoint count of 0 "
                     "([the editor](%s/other-versions/mac/editor-and-protection.md#the-ship-editor)).\n" % up)
    threats = tender_threats(m)
    if threats:
        L.append("**The tender is in reach.** %s within %s map units of the tender's circuit: an enemy that close "
                 "alerts the whole fleet to the tender, and one within 2,000 sinks it.\n" % (
                     "; ".join("Ship %d (%s) passes %s from it" % (s["slot"], s["cls"], fmt(d)) for s, d, _ in threats),
                     fmt(TENDER_ALERT)))
    L.append("## Strategy for winning\n")
    st = []
    if n >= 16:
        st.append("**You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and "
                  "ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). "
                  "Use this page's map, the radar and the periscope to find them.")
    if cat == "Destroy":
        point, near = crossing_point(m)
        prey = sorted(unarmed, key=lambda s: dist(nearest(s["path"], SUB_START), SUB_START))
        if prey:
            st.append("**Go for the unarmed ships first:** %s. They never attack. They keep to their routes until a "
                      "ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any "
                      "of them within 50,000 map units of the sub runs straight away from it at its own speed. Each "
                      "counts as much as an escort." %
                      ", ".join("ship %d (%s, %d hit points)" % (s["slot"], s["cls"], CLASS[s["cls"]][1]) for s in prey))
        if armed:
            st.append("**Once any ship spots you, all %d armed ships (%s) head for the spot where you were seen**, "
                      "wherever they are on the map, until the detection level has decayed to zero (5 minutes). "
                      "Attack before they know where you are." % (
                          len(armed), ", ".join("%d" % s["slot"] for s in armed)))
        if need < len(ships):
            st.append("You need only %d of the %d. Pick the easiest targets; there is no bonus for the rest." %
                      (need, len(ships)))
        else:
            st.append("You must sink **every** ship, escorts included, so expect to be hunted after the first "
                      "torpedo: change depth by 14 ft or more and slip away before going back in.")
        st.append("**Where to wait:** %d of the routes pass within 10,000 map units of %s (ships %s). Wait there "
                  "deep and quiet (power off or throttle 1 on the battery, below the depth in "
                  "[the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire "
                  "as they come towards you." % (len(near), where(point), ", ".join(str(s["slot"]) for s in near)))
        st.append("**Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at "
                  "level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring %d or more torpedoes for "
                  "the %d you need at the higher levels, and fire from different tubes: a tube stays busy for the "
                  "torpedo's whole run." % (2 * need, need))
        loops = [s for s in ships if s["loop"]]
        if loops:
            st.append("Ships %s loop on their routes, so a missed chance comes round again." %
                      ", ".join(str(s["slot"]) for s in loops))
        st.append("**Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route "
                  "sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on "
                  "the map screen's mine-control panel.")
    elif cat == "Mine":
        inq = [s for s in ships if tq in route_quadrants(s)]
        st.append("**Take the 19:10 loadout** when the dialog comes up: 19 torpedoes and 10 mines, two spares.")
        st.append("**Lay all %d inside quadrant %d**, then get clear: a mine arms after 7,200 time units (ten times "
                  "faster under Rapid Sub) and then destroys the sub within ±910 map units if it is shallower than "
                  "30 ft. To lay them, load tubes with mines on the map screen's "
                  "mine-control panel (one mine per tube), open the doors (Esc for the bow, - for the stern) and fire "
                  "the tubes with their number keys, at 40 ft or so on the battery at throttle 1; a tube is busy for "
                  "3,000 time units after a mine, so move on a little and use the next one." % (need, tq))
        if inq:
            pts = [p for s in inq for p in s["path"] if quadrant(int(p[0]), int(p[1])) == tq]
            mid = (sum(p[0] for p in pts) / len(pts), sum(p[1] for p in pts) / len(pts))
            st.append("**Ships %s cross quadrant %d.** Mines laid on their track, around %s, also sink them; "
                      "the kills don't count for this mission but thin out the escorts. Lay away from their track "
                      "instead if you would rather not be found while you work." %
                      (", ".join("%d (%s)" % (s["slot"], s["cls"]) for s in inq), tq, where(mid)))
        else:
            st.append("No enemy route crosses quadrant %d, so you can lay the field undisturbed once you get there."
                      % tq)
        if tisl:
            st.append("Keep off quadrant %d's island shallows: on the shoal you can't dive and you run at a quarter "
                      "of your speed." % tq)
        if armed:
            st.append("If you're spotted, the armed ships (%s) all head for the spot where you were seen; dive deep "
                      "and quiet and move away rather than fight, since sinking ships doesn't help here." % ", ".join("%d" % s["slot"] for s in armed))
    else:
        if tisl:
            i = tisl[0]
            shoal = [(cell_rect(*p)[0] + 363, cell_rect(*p)[1] + 795) for p in i["shoal"]]
            best = nearest(shoal, SUB_START)
            st.append("**Head for the shallows at about %s**, the edge of the island nearest to where you come in. "
                      "Come up to 15 ft or shallower, or surface, before you reach them: the rescue counts on the "
                      "first pass over the shoal at that depth." % where(best))
        near = []
        for s in ships:
            if tisl:
                d = min(dist(p, tisl[0]["centre"]) for p in s["path"])
                if d < 25000:
                    near.append((s, d))
        if near:
            st.append("**Ships close to the island:** %s. Arrive submerged and come up only for the last stretch, "
                      "or wait until they have moved on." % ", ".join(
                          "ship %d (%s) passes %s from it" % (s["slot"], s["cls"], fmt(d)) for s, d in near))
        else:
            st.append("No enemy route comes within 25,000 map units of the island.")
        st.append("You don't have to sink anything. Avoid contact: run on the diesels where nobody is near, on the "
                  "battery at low throttle near the routes, and dive below 45 ft if a ship comes within 25,000 map units: deeper than "
                  "that it can't see you.")
        st.append("Running onto the shoal slows the sub to a quarter of its speed and stops it diving, so after the "
                  "rescue drive straight off it the way you came. Land itself (the brown) sinks the sub.")
    if cat != "Destroy":
        st.append("**Consider Settings › Night time**%s: at night you can be seen only from half as far; being heard "
                  "is unchanged." % (" (the orders say so)" if "NIGHT" in h["orders"] else ""))
    if limit:
        back = dist(tcentre, (75000, 175000))
        need_min = minutes(to_target + back, DIESEL_PER_S)
        st.append("**Mind the clock:** %d minutes in all. The round trip on the diesels alone takes about %.0f of "
                  "them; Rapid Sub costs no mission time and cuts that to %.0f. Reports and full-page messages "
                  "count against the clock even though the game stands still behind them." %
                  (hours, need_min, minutes(to_target + back, RAPID_PER_S)))
    else:
        st.append("**No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, "
                  "shallower than 20 ft) whenever torpedoes, fuel or the battery run low.")
    st.append("On the way back, Rapid Sub becomes available again once the detection level has decayed (about a "
              "minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 "
              "or 7.")
    for s in st:
        L.append("- " + s)
    L.append("\nGeneral advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).\n")
    out = "\n".join(L)
    if up != "..":                               # a page one folder deeper: the fixed links in the text
        for doc in ("MECHANICS.md", "STRATEGY.md"):
            out = out.replace("](../%s" % doc, "](%s/%s" % (up, doc))
    return out


def index(ms, mac_extra=()):
    L = ["# Gato's 20 missions\n",
         "One page per mission in the game's mission file `M`: the orders, what the game checks for success, a map "
         "of the enemy routes and the islands, and a strategy that follows from the rules in "
         "[MECHANICS.md](../MECHANICS.md). Generated by `tools/gato_mission_docs.py` from the game's own files.\n",
         "Mission › New Mission picks a mission at random from the frame counter: from missions 1–15 below level 6, "
         "and from all 20 at level 6 and above.\n",
         "| # | Mission | Category | Goal | Target | Time limit | Ships |",
         "|---:|---|---|---|---:|---|---:|"]
    for m in ms:
        h = m["header"]
        goal = {"Destroy": "sink %d" % h["required"], "Mine": "lay %d mines" % h["required"],
                "Rescue": "reach the island"}[h["category"]]
        L.append("| %d | [%s](mission%02d.md) | %s | %s | %d | %s | %d |" % (
            m["n"], TITLES[m["n"]], m["n"], h["category"], goal, h["quadrant"],
            "%d min" % h["hours"] if h["hours"] >= 15 else "none", len(m["ships"])))
    L.append("\nEvery mission ends the same way: once the task is done, bring the sub back to the allied area, "
             "quadrants 1, 2, 6 and 7 in the south-west, within the time limit if there is one.\n")
    if mac_extra:
        L += ["## The Macintosh version's other ten missions\n",
              "The ST's 20 missions are the Macintosh version's missions 1–10 and 21–30 (the Mac numbers are in "
              "each page's table). The Mac's records 11–20 are the slots of its Mission Creator, which the ST "
              "doesn't have: the player edits them with Mission › Mission 1–10 and plays them with Play my "
              "mission…, and Radio new picks from them too. The disk ships with these ten in the slots, made with "
              "the same editor as the built-in missions ([the editor](../other-versions/mac/editor-and-protection.md)). "
              "Their pages use the ST's rules and map.\n",
              "| Mac # | Mission | Category | Goal | Target | Time limit | Ships |",
              "|---:|---|---|---|---:|---|---:|"]
        for m in mac_extra:
            h = m["header"]
            goal = {"Destroy": "sink %d" % h["required"], "Mine": "lay %d mines" % h["required"],
                    "Rescue": "reach the island"}[h["category"]]
            L.append("| %d | [%s](mac/mission%02d.md) | %s | %s | %d | %s | %d |" % (
                m["n"], MAC_TITLES[m["n"]], m["n"], h["category"], goal, h["quadrant"],
                "%d min" % h["hours"] if h["hours"] >= 15 else "none", h["ships"]))
        L.append("")
    return "\n".join(L)


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "extracted", "GATO")
    dst = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "missions")
    os.makedirs(dst, exist_ok=True)
    cells = terrain_map(os.path.join(src, "P.1"))
    isl = islands(cells)
    ms = load_missions(os.path.join(src, "M"))
    mac_file = os.path.join(ROOT, "other-versions", "mac", "extracted", "Mission File.data")
    mac = load_missions(mac_file) if os.path.exists(mac_file) else []
    for m in ms:
        with open(os.path.join(dst, "mission%02d.svg" % m["n"]), "w") as f:
            f.write(svg_map(m, cells, isl))
        with open(os.path.join(dst, "mission%02d.md" % m["n"]), "w") as f:
            f.write(page(m, isl, ms, mac=mac[MAC_OF_ST[m["n"]] - 1] if mac else None))
    extra = [m for m in mac if m["n"] not in MAC_OF_ST.values()]
    if extra:
        global SUB_START
        st_start, SUB_START = SUB_START, MAC_SUB_START
        os.makedirs(os.path.join(dst, "mac"), exist_ok=True)
        for m in extra:
            with open(os.path.join(dst, "mac", "mission%02d.svg" % m["n"]), "w") as f:
                f.write(svg_map(m, cells, isl))
            with open(os.path.join(dst, "mac", "mission%02d.md" % m["n"]), "w") as f:
                f.write(page(m, isl, mac, title=MAC_TITLES[m["n"]], up="../..", mac_only=True))
        SUB_START = st_start
    with open(os.path.join(dst, "README.md"), "w") as f:
        f.write(index(ms, extra))
    print("islands found in quadrants", sorted(i["quadrant"] for i in isl))
    print("wrote %d missions to %s" % (len(ms), dst))


if __name__ == "__main__":
    main()
