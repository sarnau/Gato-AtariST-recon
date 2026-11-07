# Mission 1: Mine quadrant 20

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> PROCEED TO QUADRANT 20 AND MINE HEAVILY. ENEMY ALERTED TO ALLIED ACTIVITY IN AREA.

## The goal

Lay **8 mines in quadrant 20**. A mine counts once its fuse has run out and it is live, and only if it lies in the target quadrant; mines laid elsewhere don't count. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Mine |
| Required | 8 mines, armed, in quadrant 20 |
| Target quadrant | 20 |
| Time limit | 45 units of 3,600 frames: 45 minutes at 60 Hz, 54 at 50 Hz |
| Enemy ships | 7: 4 PT Boats, 3 Destroyers |
| Who attacks | 7: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 1, the same |
| Loadout | the dialog comes up when the mission starts: take 19:10 for the most mines |

## The map

![Mission 1 map](mission01.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 20 lies north-east of the start, about 160,447 map units (3.2 quadrants) to its centre: some 11 minutes on the diesels at flank, or 1.2 with Rapid Sub. It has no island. The enemy ships start in quadrants 10, 14, 19, 20.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 19 → 18 → 19 | 10 | waypoint 1 | 100,830 (q 19) |
| 2 | PT Boat | 37 | 30 | 14 | 11 | waypoint 1 | 78,413 (q 14) |
| 3 | PT Boat | 37 | 30 | 10 → 9 → 10 | 11 | waypoint 1 | 108,500 (q 9) |
| 4 | Destroyer | 45 | 35 | 19 → 20 → 15 → 20 → 19 | 14 | waypoint 1 | 134,213 (q 15) |
| 5 | Destroyer | 45 | 35 | 14 → 19 → 20 → 15 → 14 → 9 → 14 | 14 | waypoint 1 | 66,577 (q 14) |
| 6 | Destroyer | 45 | 35 | 10 → 15 → 10 → 5 → 10 → 9 → 10 → 9 | 13 | waypoint 1 | 108,385 (q 9) |
| 7 | PT Boat | 37 | 30 | 20 | 7 | waypoint 1 | 147,950 (q 20) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Take the 19:10 loadout** when the dialog comes up: 19 torpedoes and 10 mines, two spares.
- **Lay all 8 inside quadrant 20**, then get clear: a mine arms after 7,200 time units (ten times faster under Rapid Sub) and then destroys the sub within ±910 map units if it is shallower than 30 ft. To lay them, load tubes with mines on the map screen's mine-control panel (one mine per tube), open the doors (Esc for the bow, - for the stern) and fire the tubes with their number keys, at 40 ft or so on the battery at throttle 1; a tube is busy for 3,000 time units after a mine, so move on a little and use the next one.
- **Ships 4 (Destroyer), 5 (Destroyer), 7 (PT Boat) cross quadrant 20.** Mines laid on their track, around (221,365, 25,905), quadrant 20, also sink them; the kills don't count for this mission but thin out the escorts. Lay away from their track instead if you would rather not be found while you work.
- If you're spotted, the armed ships (1, 2, 3, 4, 5, 6, 7) all head for the spot where you were seen; dive deep and quiet and move away rather than fight, since sinking ships doesn't help here.
- **Consider Settings › Night time**: at night you can be seen only from half as far; being heard is unchanged.
- **Mind the clock:** 45 minutes in all. The round trip on the diesels alone takes about 27 of them; Rapid Sub costs no mission time and cuts that to 3. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
