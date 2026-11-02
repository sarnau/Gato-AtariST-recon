#!/usr/bin/env python3
"""Fill docs/page.template.html with the mission table and four route maps.

    python3 tools/build_page.py

Needs decoded/missions.csv and decoded/maps/ (gato_dump.py, gato_maps.py).
"""
import collections
import csv
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TAG = {"Destroy": "t-destroy", "Rescue": "t-rescue", "Mine": "t-mine"}


def map_svg(n):
    s = open(os.path.join(ROOT, "decoded", "maps", "mission%02d.svg" % n)).read()
    # drop the fixed width and the title line; the figure caption replaces it
    s = s.replace(' width="500"', "", 1)
    s = re.sub(r'<text x="0" y="-8"[^>]*>.*?</text>', "", s, count=1)
    return s.replace('viewBox="0 -24 500 424"', 'viewBox="0 0 500 400" role="img"', 1)


def missions():
    rows = []
    for r in csv.DictReader(open(os.path.join(ROOT, "decoded", "missions.csv"))):
        c = collections.Counter(r["classes"].split(" / "))
        ships = ", ".join("%d %s" % (v, k) for k, v in c.most_common())
        hours = int(r["hours"])
        limit = "%d h" % hours if hours >= 15 else "none"
        rows.append('<tr><td class="n">%s</td><td><span class="tag %s">%s</span></td><td class="n">%s</td>'
                    '<td class="n">%s</td><td class="n">%s</td><td>%s</td></tr>'
                    % (r["mission"], TAG[r["category"]], r["category"], r["required"], r["quadrant"], limit, ships))
    return "\n".join(rows)


def main():
    page = open(os.path.join(ROOT, "docs", "page.template.html")).read()
    for n in (1, 2, 6, 17):
        page = page.replace("{{MAP%d}}" % n, map_svg(n))
    page = page.replace("{{MISSIONS}}", missions())
    out = os.path.join(ROOT, "docs", "gato-teardown.html")
    open(out, "w").write(page)
    print(out)


if __name__ == "__main__":
    main()
