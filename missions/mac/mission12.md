# Macintosh mission 12: Downed pilot, 60 minutes

[All missions](../README.md) · [Mechanics](../../MECHANICS.md) · [Strategy](../../STRATEGY.md)

**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's own missions: Mission › Mission 2 opens this slot in the Mac's Mission Creator, and Mission › Play my mission… plays it as "my mission 2" ([the editor](../../other-versions/mac/editor-and-protection.md#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 ([formats/other-versions.md](../../formats/other-versions.md#m-the-missions)). The record has the same layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.

## Orders

> MAYDAY. RESCUE DOWNED PILOT ON ISLAND IN QUADRANT 10. STRONG ANTI-SUB TACTICS IN AREA. RECOMMEND NIGHT RESCUE.

## The goal

Reach the island in **quadrant 10** and run onto its shallows (the shoal round the coast) with the sub shallower than 15 ft. The game checks the quadrant, the depth and that the sub is on shoal, nothing else: the enemy ships play no part in it. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Rescue |
| Target quadrant | 10 |
| Time limit | 60 units of 3,600 frames: 60 minutes at 60 Hz, 72 at 50 Hz |
| Enemy ships | 6: 6 PT Boats |
| Who attacks | 6: the PT boats and destroyers (Aggressive by default) |
| Offered | in the Macintosh version only: Play my mission… 2, and Radio new at every level |

## The map

![Mission 12 map](mission12.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 2, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 10 lies east of the start, about 152,971 map units (3.1 quadrants) to its centre: some 11 minutes on the diesels at flank, or 1.1 with Rapid Sub. It holds an island at about (220,822, 135,742), with 301 chart pixels of shallows round it. The enemy ships start in quadrants 5, 10, 14, 15.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 5 → 4 → 3 → 4 → 9 → 10 → 5 → 10 | 20 | waypoint 1 | 76,746 (q 3) |
| 2 | PT Boat | 37 | 30 | 10 → 9 → 10 → 9 → 8 → 9 | 19 | waypoint 7 | 74,206 (q 8) |
| 3 | PT Boat | 37 | 30 | 5 → 4 → 3 → 4 → 5 | 19 | waypoint 1 | 74,397 (q 3) |
| 4 | PT Boat | 37 | 30 | 14 → 9 → 10 → 15 | 16 | waypoint 7 | 121,923 (q 14) |
| 5 | PT Boat | 37 | 30 | 10 → 5 → 10 → 9 → 10 | 18 | waypoint 1 | 124,434 (q 9) |
| 6 | PT Boat | 37 | 30 | 15 → 10 → 9 → 14 → 15 → 14 | 16 | waypoint 1 | 133,231 (q 14) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Head for the shallows at about (208,285, 134,355), quadrant 10**, the edge of the island nearest to where you come in. Come up to 15 ft or shallower, or surface, before you reach them: the rescue counts on the first pass over the shoal at that depth.
- **Ships close to the island:** ship 1 (PT Boat) passes 7,661 from it, ship 2 (PT Boat) passes 20,838 from it, ship 5 (PT Boat) passes 17,074 from it. Arrive submerged and come up only for the last stretch, or wait until they have moved on.
- You don't have to sink anything. Avoid contact: run on the diesels where nobody is near, on the battery at low throttle near the routes, and dive below 45 ft if a ship comes within 25,000 map units: deeper than that it can't see you.
- Running onto the shoal slows the sub to a quarter of its speed and stops it diving, so after the rescue drive straight off it the way you came. Land itself (the brown) sinks the sub.
- **Consider Settings › Night time** (the orders say so): at night you can be seen only from half as far; being heard is unchanged.
- **Mind the clock:** 60 minutes in all. The round trip on the diesels alone takes about 22 of them; Rapid Sub costs no mission time and cuts that to 2. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../../STRATEGY.md).
