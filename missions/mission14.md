# Mission 14: Mine the shipping lane

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> URGENT. HEAVILY MINE SHIPPING LANE NORTH SIDE OF ISLAND IN QUADRANT 19. SUPPLY SHIPS MOVING FROM QUADRANT 10 TO ISLAND IN QUADRANT 16.

## The goal

Lay **8 mines in quadrant 19**. A mine counts once its fuse has run out and it is live, and only if it lies in the target quadrant; mines laid elsewhere don't count. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Mine |
| Required | 8 mines, armed, in quadrant 19 |
| Target quadrant | 19 |
| Time limit | none (the time byte is 1; only 15 or more is a limit) |
| Enemy ships | 6: 1 PT Boat, 2 Destroyers, 2 Troop Carriers, 1 Freighter |
| Who attacks | 3: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 24, the same |
| Loadout | the dialog comes up when the mission starts: take 19:10 for the most mines |

## The map

![Mission 14 map](mission14.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrant 10.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 10 → 15 → 14 → 19 → 18 → 17 → 16 | 18 | waypoint 7 | 88,544 (q 14) |
| 2 | Destroyer | 45 | 35 | 10 → 15 → 14 → 19 → 18 → 17 → 16 | 16 | waypoint 6 | 91,691 (q 16) |
| 3 | Troop Carrier | 41 | 20 | 10 → 15 → 14 → 19 → 18 → 17 → 16 | 18 | waypoint 10 | 88,086 (q 16) |
| 4 | Troop Carrier | 41 | 20 | 10 → 15 → 14 → 19 → 18 → 17 → 16 | 20 | waypoint 10 | 90,921 (q 18) |
| 5 | Destroyer | 45 | 35 | 10 → 15 → 14 → 19 → 18 → 17 → 16 → 17 → 16 | 19 | waypoint 9 | 92,462 (q 16) |
| 6 | Freighter | 43 | 20 | 10 → 15 → 14 → 19 → 18 → 17 → 16 → 17 → 16 | 20 | waypoint 14 | 90,053 (q 17) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Take the 19:10 loadout** when the dialog comes up: 19 torpedoes and 10 mines, two spares.
- **Lay all 8 inside quadrant 19**, then get clear: a mine arms after 7,200 time units (ten times faster under Rapid Sub) and then destroys the sub within ±910 map units if it is shallower than 30 ft. To lay them, load tubes with mines on the map screen's mine-control panel (one mine per tube), open the doors (Esc for the bow, - for the stern) and fire the tubes with their number keys, at 40 ft or so on the battery at throttle 1; a tube is busy for 3,000 time units after a mine, so move on a little and use the next one.
- **Ships 1 (PT Boat), 2 (Destroyer), 3 (Troop Carrier), 4 (Troop Carrier), 5 (Destroyer), 6 (Freighter) cross quadrant 19.** Mines laid on their track, around (161,498, 45,056), quadrant 19, also sink them; the kills don't count for this mission but thin out the escorts. Lay away from their track instead if you would rather not be found while you work.
- Keep off quadrant 19's island shallows: on the shoal you can't dive and you run at a quarter of your speed.
- If you're spotted, the armed ships (1, 2, 5) all head for the spot where you were seen; dive deep and quiet and move away rather than fight, since sinking ships doesn't help here.
- **Consider Settings › Night time**: at night you can be seen only from half as far; being heard is unchanged.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
