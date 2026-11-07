# Mission 12: Special services agent

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> TOP SECRET. ALLIED SPECIAL SERVICES AGENT HAS SABOTAGED AIRSTRIP ON ISLAND IN QUADRANT 5. RESCUE TONIGHT AND RETURN AGENT TO ALLIED QUADRANTS.

## The goal

Reach the island in **quadrant 5** and run onto its shallows (the shoal round the coast) with the sub shallower than 15 ft. The game checks the quadrant, the depth and that the sub is on shoal, nothing else: the enemy ships play no part in it. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Rescue |
| Target quadrant | 5 |
| Time limit | 45 units of 3,600 frames: 45 minutes at 60 Hz, 54 at 50 Hz |
| Enemy ships | 8: 4 PT Boats, 4 Destroyers |
| Who attacks | 8: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 22, the same |

## The map

![Mission 12 map](mission12.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 5 lies south-east of the start, about 146,776 map units (2.9 quadrants) to its centre: some 10 minutes on the diesels at flank, or 1.1 with Rapid Sub. It holds an island at about (222,429, 181,579), with 217 chart pixels of shallows round it. The enemy ships start in quadrants 4, 5, 9, 10.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 4 | 12 | waypoint 1 | 83,302 (q 4) |
| 2 | PT Boat | 37 | 30 | 5 | 13 | waypoint 1 | 128,644 (q 5) |
| 3 | Destroyer | 45 | 35 | 9 → 8 → 9 → 10 → 9 | 18 | waypoint 1 | 54,811 (q 8) |
| 4 | Destroyer | 45 | 35 | 10 → 9 → 8 → 9 → 14 → 9 → 10 | 14 | waypoint 1 | 50,916 (q 8) |
| 5 | Destroyer | 45 | 35 | 5 → 10 → 9 → 14 → 13 → 8 → 9 → 4 → 5 | 15 | waypoint 1 | 36,294 (q 13) |
| 6 | Destroyer | 45 | 35 | 5 → 10 → 9 → 14 → 13 → 8 → 9 → 4 → 5 | 16 | waypoint 1 | 35,812 (q 13) |
| 7 | PT Boat | 37 | 30 | 5 → 10 → 9 → 14 → 13 → 8 → 9 → 4 → 5 | 16 | waypoint 1 | 34,846 (q 8) |
| 8 | PT Boat | 37 | 30 | 5 → 10 → 9 → 14 → 13 → 8 → 9 → 4 → 5 | 17 | waypoint 1 | 34,482 (q 8) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Head for the shallows at about (214,828, 170,925), quadrant 5**, the edge of the island nearest to where you come in. Come up to 15 ft or shallower, or surface, before you reach them: the rescue counts on the first pass over the shoal at that depth.
- **Ships close to the island:** ship 2 (PT Boat) passes 13,238 from it, ship 5 (Destroyer) passes 13,452 from it, ship 6 (Destroyer) passes 15,141 from it, ship 7 (PT Boat) passes 13,780 from it, ship 8 (PT Boat) passes 15,854 from it. Arrive submerged and come up only for the last stretch, or wait until they have moved on.
- You don't have to sink anything. Avoid contact: run on the diesels where nobody is near, on the battery at low throttle near the routes, and dive below 45 ft if a ship comes within 25,000 map units: deeper than that it can't see you.
- Running onto the shoal slows the sub to a quarter of its speed and stops it diving, so after the rescue drive straight off it the way you came. Land itself (the brown) sinks the sub.
- **Consider Settings › Night time** (the orders say so): at night you can be seen only from half as far; being heard is unchanged.
- **Mind the clock:** 45 minutes in all. The round trip on the diesels alone takes about 21 of them; Rapid Sub costs no mission time and cuts that to 2. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
