# Mission 16: Fuel depot

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> INTELLIGENCE REPORTS MAJOR FUEL DEPOT UNDER CONSTRUCTIONON ISLAND IN QUADRANT 9. PERFORM HARBOR MINING ASSIGNMENT AFTER DARK. LAY MINES OFF EAST COAST TO ENSURE SINKING OF SUPPLY TANKERS.

## The goal

Lay **8 mines in quadrant 9**. A mine counts once its fuse has run out and it is live, and only if it lies in the target quadrant; mines laid elsewhere don't count. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Mine |
| Required | 8 mines, armed, in quadrant 9 |
| Target quadrant | 9 |
| Time limit | 30 units of 3,600 frames: 30 minutes at 60 Hz, 36 at 50 Hz |
| Enemy ships | 5: 2 PT Boats, 3 Tankers |
| Who attacks | 2: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission only at level 6 and above, or Extra Missions |
| Macintosh version | mission 26, the same |
| Loadout | the dialog comes up when the mission starts: take 19:10 for the most mines |

## The map

![Mission 16 map](mission16.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 9 lies east of the start, about 84,221 map units (1.7 quadrants) to its centre: some 6 minutes on the diesels at flank, or 0.6 with Rapid Sub. It holds an island at about (171,249, 124,355), with 334 chart pixels of shallows round it. The enemy ships start in quadrants 5, 20.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 5 → 4 → 9 → 8 → 9 | 17 | waypoint 6 | 55,716 (q 8) |
| 2 | PT Boat | 37 | 30 | 5 → 10 → 9 → 14 → 9 → 8 → 9 | 14 | waypoint 2 | 52,109 (q 8) |
| 3 | Tanker | 39 | 20 | 20 → 15 → 14 → 9 → 10 → 15 → 20 | 18 | waypoint 1 | 85,817 (q 9) |
| 4 | Tanker | 39 | 20 | 20 → 15 → 14 → 9 → 10 → 15 → 20 | 11 | waypoint 1 | 87,920 (q 9) |
| 5 | Tanker | 39 | 20 | 20 → 15 → 14 → 9 → 10 → 15 → 20 | 15 | waypoint 1 | 89,535 (q 9) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Take the 19:10 loadout** when the dialog comes up: 19 torpedoes and 10 mines, two spares.
- **Lay all 8 inside quadrant 9**, then get clear: a mine arms after 7,200 time units (ten times faster under Rapid Sub) and then destroys the sub within ±910 map units if it is shallower than 30 ft. To lay them, load tubes with mines on the map screen's mine-control panel (one mine per tube), open the doors (Esc for the bow, - for the stern) and fire the tubes with their number keys, at 40 ft or so on the battery at throttle 1; a tube is busy for 3,000 time units after a mine, so move on a little and use the next one.
- **Ships 1 (PT Boat), 2 (PT Boat), 3 (Tanker), 4 (Tanker), 5 (Tanker) cross quadrant 9.** Mines laid on their track, around (179,607, 123,292), quadrant 9, also sink them; the kills don't count for this mission but thin out the escorts. Lay away from their track instead if you would rather not be found while you work.
- Keep off quadrant 9's island shallows: on the shoal you can't dive and you run at a quarter of your speed.
- If you're spotted, the armed ships (1, 2) all head for the spot where you were seen; dive deep and quiet and move away rather than fight, since sinking ships doesn't help here.
- **Consider Settings › Night time**: at night you can be seen only from half as far; being heard is unchanged.
- **Mind the clock:** 30 minutes in all. The round trip on the diesels alone takes about 14 of them; Rapid Sub costs no mission time and cuts that to 1. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
