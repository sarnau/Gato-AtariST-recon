# Mission 13: Spy force

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> ALLIED SPY FORCE STRANDED ON ISLAND IN QUADRANT 9, 13 OR 14. RESCUE AND RETURN TO ALLIED QUADRANTS.

## The goal

Reach the island in **quadrant 14** and run onto its shallows (the shoal round the coast) with the sub shallower than 15 ft. The game checks the quadrant, the depth and that the sub is on shoal, nothing else: the enemy ships play no part in it. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Rescue |
| Target quadrant | 14 |
| Time limit | 60 units of 3,600 frames: 60 minutes at 60 Hz, 72 at 50 Hz |
| Enemy ships | 8: 4 PT Boats, 4 Destroyers |
| Who attacks | 8: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 23, the same |

## The map

![Mission 13 map](mission13.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 14 lies north-east of the start, about 92,159 map units (1.8 quadrants) to its centre: some 7 minutes on the diesels at flank, or 0.7 with Rapid Sub. It holds an island at about (172,576, 74,403), with 254 chart pixels of shallows round it. The enemy ships start in quadrants 9, 10, 13, 14, 15, 18, 19.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 18 | 11 | waypoint 1 | 71,000 (q 18) |
| 2 | PT Boat | 37 | 30 | 19 → 18 → 19 | 11 | waypoint 1 | 98,725 (q 19) |
| 3 | PT Boat | 37 | 30 | 14 | 10 | waypoint 1 | 73,640 (q 14) |
| 4 | Destroyer | 45 | 35 | 13 → 8 → 13 → 14 → 9 → 8 → 13 | 15 | waypoint 1 | 31,356 (q 13) |
| 5 | Destroyer | 45 | 35 | 10 → 15 → 20 → 19 → 18 → 19 → 14 → 9 → 10 | 10 | waypoint 1 | 72,275 (q 14) |
| 6 | Destroyer | 45 | 35 | 15 → 20 → 19 → 18 → 17 → 18 → 13 → 14 → 9 → 10 | 14 | waypoint 1 | 65,917 (q 18) |
| 7 | PT Boat | 37 | 30 | 19 → 14 → 13 → 8 → 9 → 14 → 15 → 14 → 19 → 14 → 15 → 14 → 19 → 14 | 17 | waypoint 10 | 22,676 (q 13) |
| 8 | Destroyer | 45 | 35 | 9 → 8 → 9 | 8 | waypoint 1 | 50,359 (q 8) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Head for the shallows at about (162,484, 83,475), quadrant 14**, the edge of the island nearest to where you come in. Come up to 15 ft or shallower, or surface, before you reach them: the rescue counts on the first pass over the shoal at that depth.
- **Ships close to the island:** ship 3 (PT Boat) passes 13,898 from it, ship 4 (Destroyer) passes 23,524 from it, ship 5 (Destroyer) passes 15,483 from it, ship 6 (Destroyer) passes 16,805 from it, ship 7 (PT Boat) passes 14,799 from it. Arrive submerged and come up only for the last stretch, or wait until they have moved on.
- You don't have to sink anything. Avoid contact: run on the diesels where nobody is near, on the battery at low throttle near the routes, and dive below 45 ft if a ship comes within 25,000 map units: deeper than that it can't see you.
- Running onto the shoal slows the sub to a quarter of its speed and stops it diving, so after the rescue drive straight off it the way you came. Land itself (the brown) sinks the sub.
- **Consider Settings › Night time**: at night you can be seen only from half as far; being heard is unchanged.
- **Mind the clock:** 60 minutes in all. The round trip on the diesels alone takes about 17 of them; Rapid Sub costs no mission time and cuts that to 2. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
