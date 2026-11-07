# Mission 15: Convoy at all costs

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> INTELLIGENCE REPORTS CONVOY MOVING FROM QUADRANT 11 TOWARD QUADRANT 19. DESTROY CONVOY AT ALL COSTS.

## The goal

Sink **3** of the 5 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 3 ships sunk |
| Target quadrant | 19 |
| Time limit | 45 units of 3,600 frames: 45 minutes at 60 Hz, 54 at 50 Hz |
| Enemy ships | 5: 1 PT Boat, 3 Destroyers, 1 Tanker |
| Who attacks | 4: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 25, the same |

## The map

![Mission 15 map](mission15.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 11, 13, 14.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 13 → 8 → 13 | 11 | waypoint 1 | 32,843 (q 13) |
| 2 | Destroyer | 45 | 35 | 14 | 11 | waypoint 1 | 75,389 (q 14) |
| 3 | Destroyer | 45 | 35 | 11 → 16 → 17 → 18 → 19 → 18 → 17 → 16 | 20 | waypoint 11 | 82,998 (q 17) |
| 4 | Tanker | 39 | 20 | 11 → 16 → 17 → 18 → 19 → 18 → 17 → 16 → 17 → 16 → 17 | 18 | waypoint 10 | 84,526 (q 17) |
| 5 | Destroyer | 45 | 35 | 11 → 16 → 17 → 18 → 19 → 18 → 17 → 16 → 17 → 16 | 17 | waypoint 10 | 81,214 (q 17) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Go for the unarmed ships first:** ship 4 (Tanker, 39 hit points). They never attack. They keep to their routes until a ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any of them within 50,000 map units of the sub runs straight away from it at its own speed. Each counts as much as an escort.
- **Once any ship spots you, all 4 armed ships (1, 2, 3, 5) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 3 of the 5. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 3 of the routes pass within 10,000 map units of (53,772, 42,077), quadrant 17 (ships 3, 4, 5). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 6 or more torpedoes for the 3 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **Mind the clock:** 45 minutes in all. The round trip on the diesels alone takes about 22 of them; Rapid Sub costs no mission time and cuts that to 2. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
