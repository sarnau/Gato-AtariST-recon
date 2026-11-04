#!/usr/bin/env python3
"""Put Gato's pictures on one local HTML page: decoded/gallery.html.

    python3 tools/build_gallery.py

Needs decoded/shapes/ (gato_dump.py) and images/ (neo.py). The page holds the
game's own artwork, so it is for looking at here, not for publishing.
"""
import base64
import html
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHAPES = os.path.join(ROOT, "decoded", "shapes")
SCREENS = [("T.0.png", "T.0: title screen"), ("1.1.png", "1.1: control room panel"),
           ("P.1.png", "P.1: mine control and minefield view")]
# SHIPS.GEP picture numbers, see FORMATS.md
GROUPS = [("Ship views", "SHIPS.GEP pictures 0–41, seen through the periscope. The aspect is the ship's course "
           "relative to your line of sight: 0° heading away, 90° crossing left to right, 180° coming towards you. "
           "The game makes the missing aspects by mirroring.", range(0, 42)),
          ("Island skylines", "SHIPS.GEP pictures 42–53, seen from the sea", range(42, 54)),
          ("Islands from above", "SHIPS.GEP pictures 54–65, drawn on the quadrant chart", range(54, 66))]

# Where load_ship_and_island_pictures puts each SHIPS.GEP picture, counting chart_pictures[18] then view_pictures[84] as one table.
# Ship views live at 18 + class * 12 + aspect; islands from above at 0..17; skylines at 90..101.
SLOTS = ([18] + list(range(24, 31)) + [33, 36, 37, 38, 40, 41, 42] + list(range(48, 55)) + list(range(60, 67))
         + list(range(72, 79)) + list(range(84, 102)) + [0, 1, 3, 5, 6, 8, 9, 10, 13, 14, 15, 17])
CLASSES = ["PT boat", "Destroyer", "Freighter", "Troop carrier", "Tanker", "Subtender"]
ISLAND_QUADRANTS = [2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18, 19]   # island_quadrants[] in init_ship_avoidance_island_rects


def picture_caption(n):
    slot = SLOTS[n]
    if n < 42:
        cls, aspect = divmod(slot - 18, 12)
        return "#%d · %s, aspect %d°" % (n, CLASSES[cls], aspect * 30)
    return "#%d · quadrant %d" % (n, ISLAND_QUADRANTS[(n - 42) % 12])

CSS = """
:root { --bg: #f4f5f7; --card: #fff; --ink: #1d2733; --muted: #5d6b7a; --line: #d8dde3; }
@media (prefers-color-scheme: dark) {
  :root { --bg: #15191e; --card: #20262d; --ink: #e6eaee; --muted: #9aa6b2; --line: #333c46; }
}
* { box-sizing: border-box; }
body { margin: 0; padding: 24px 16px 48px; background: var(--bg); color: var(--ink);
       font: 15px/1.5 -apple-system, system-ui, sans-serif; }
main { max-width: 1100px; margin: 0 auto; }
h1 { font-size: 24px; margin: 0 0 4px; }
h2 { font-size: 18px; margin: 32px 0 2px; }
p { margin: 0 0 12px; color: var(--muted); }
.grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(200px, 1fr)); gap: 12px; }
.grid.wide { grid-template-columns: repeat(auto-fill, minmax(320px, 1fr)); }
figure { margin: 0; background: var(--card); border: 1px solid var(--line); border-radius: 8px; padding: 8px; }
figure svg, figure img { display: block; width: 100%; height: auto; background: #fff; border-radius: 4px; }
figure img { image-rendering: pixelated; }
figcaption { font-size: 12px; color: var(--muted); margin-top: 6px; font-variant-numeric: tabular-nums; }
"""


def svg(name):
    s = open(os.path.join(SHAPES, name)).read()
    return re.sub(r' width="\d+"', "", s, count=1)


def figure(body, caption):
    return "<figure>%s<figcaption>%s</figcaption></figure>" % (body, html.escape(caption))


def main():
    out = ["<!doctype html><html lang=en><head><meta charset=utf-8>",
           '<meta name=viewport content="width=device-width,initial-scale=1">',
           "<title>Gato artwork</title><style>%s</style></head><body><main>" % CSS,
           "<h1>Gato artwork</h1><p>Every picture decoded from the disk: NEOchrome screens and GEM metafile drawings.</p>",
           "<h2>Screens</h2><p>NEOchrome files, medium resolution, doubled vertically.</p><div class='grid wide'>"]
    for png, caption in SCREENS:
        data = base64.b64encode(open(os.path.join(ROOT, "images", png), "rb").read()).decode()
        out.append(figure('<img alt="%s" src="data:image/png;base64,%s">' % (html.escape(caption), data), caption))
    out.append("</div>")
    for title, note, pics in GROUPS:
        out.append("<h2>%s</h2><p>%s</p><div class='grid'>" % (html.escape(title), html.escape(note)))
        for n in pics:
            out.append(figure(svg("SHIPS_GEP_%02d.svg" % n), picture_caption(n)))
        out.append("</div>")
    out.append("<h2>Other drawings</h2><p>C1.GEX (cracked glass over a damaged dial) and C2.GEX (the crack across the periscope view when the sub is lost).</p><div class='grid wide'>")
    for f in ("C1_GEX_00.svg", "C2_GEX_00.svg"):
        out.append(figure(svg(f), f[:6].replace("_", ".")))
    out.append("</div></main></body></html>")
    path = os.path.join(ROOT, "decoded", "gallery.html")
    open(path, "w").write("\n".join(out))
    print(path)


if __name__ == "__main__":
    main()
