# Macintosh mission 18: Survivors in quadrant 18

[All missions](../README.md) · [Mechanics](../../MECHANICS.md) · [Strategy](../../STRATEGY.md)

**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's own missions: Mission › Mission 8 opens this slot in the Mac's Mission Creator, and Mission › Play my mission… plays it as "my mission 8" ([the editor](../../other-versions/mac/editor-and-protection.md#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 ([formats/other-versions.md](../../formats/other-versions.md#m-the-missions)). The record has the same layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.

## Orders

> US SUBMARINE DESTROYED IN QUADRANT 18. APPROACH AND RESCUE ANY SURVIVORS.

## The goal

Reach the island in **quadrant 18** and run onto its shallows (the shoal round the coast) with the sub shallower than 15 ft. The game checks the quadrant, the depth and that the sub is on shoal, nothing else: the enemy ships play no part in it. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Rescue |
| Target quadrant | 18 |
| Time limit | none (the time byte is 2; only 15 or more is a limit) |
| Enemy ships | 5: 3 PT Boats, 1 Destroyer, 1 Tanker |
| Who attacks | 4: the PT boats and destroyers (Aggressive by default) |
| Offered | in the Macintosh version only: Play my mission… 8, and Radio new at every level |

## The map

![Mission 18 map](mission18.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 2, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 18 lies north of the start, about 139,284 map units (2.8 quadrants) to its centre: some 10 minutes on the diesels at flank, or 1.0 with Rapid Sub. It holds an island at about (120,249, 18,351), with 266 chart pixels of shallows round it. The enemy ships start in quadrants 17, 18, 19.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 18 → 17 → 18 → 13 → 14 → 15 → 10 → 9 → 14 → 13 → 12 → 17 → 12 → 13 → 17 | 20 | waypoint 14 | 87,431 (q 12) |
| 2 | PT Boat | 37 | 30 | 18 → 13 → 18 → 13 | 8 | waypoint 1 | 108,478 (q 13) |
| 3 | Destroyer | 45 | 35 | 19 → 20 → 15 → 10 → 5 | 15 | waypoint 8 | 131,034 (q 5) |
| 4 | Tanker | 39 | 20 | 19 → 20 → 15 → 10 → 5 | 15 | waypoint 8 | 128,062 (q 5) |
| 5 | PT Boat | 37 | 30 | 17 → 18 → 19 → 18 → 13 → 18 → 17 → 12 → 13 → 18 → 13 | 20 | waypoint 15 | 96,668 (q 13) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Head for the shallows at about (110,867, 29,415), quadrant 18**, the edge of the island nearest to where you come in. Come up to 15 ft or shallower, or surface, before you reach them: the rescue counts on the first pass over the shoal at that depth.
- **Ships close to the island:** ship 1 (PT Boat) passes 19,828 from it, ship 2 (PT Boat) passes 7,693 from it, ship 5 (PT Boat) passes 5,240 from it. Arrive submerged and come up only for the last stretch, or wait until they have moved on.
- You don't have to sink anything. Avoid contact: run on the diesels where nobody is near, on the battery at low throttle near the routes, and dive below 45 ft if a ship comes within 25,000 map units: deeper than that it can't see you.
- Running onto the shoal slows the sub to a quarter of its speed and stops it diving, so after the rescue drive straight off it the way you came. Land itself (the brown) sinks the sub.
- **Consider Settings › Night time**: at night you can be seen only from half as far; being heard is unchanged.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../../STRATEGY.md).
