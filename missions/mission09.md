# Mission 9: PT boat patrols

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> SEEK AND DESTROY JAPANESE PT BOATS PATROLLING ENEMY ISLANDS.ENEMY ALERTED TO ALLIED ACTIVITY.

## The goal

Sink **4** of the 8 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 4 ships sunk |
| Target quadrant | 19 |
| Time limit | 60 units of 3,600 frames: 60 minutes at 60 Hz, 72 at 50 Hz |
| Enemy ships | 8: 8 PT Boats |
| Who attacks | 8: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 9 (there: 8 ships required) |

## The map

![Mission 9 map](mission09.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 5, 9, 10, 13, 14, 18, 19.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 18 | 12 | waypoint 1 | 71,211 (q 18) |
| 2 | PT Boat | 37 | 30 | 19 | 14 | waypoint 1 | 99,300 (q 19) |
| 3 | PT Boat | 37 | 30 | 13 | 11 | waypoint 1 | 31,979 (q 13) |
| 4 | PT Boat | 37 | 30 | 14 | 15 | waypoint 1 | 75,389 (q 14) |
| 5 | PT Boat | 37 | 30 | 9 → 8 → 9 | 12 | waypoint 1 | 55,084 (q 8) |
| 6 | PT Boat | 37 | 30 | 13 → 8 → 9 → 14 → 15 → 14 → 19 → 14 | 13 | waypoint 1 | 20,889 (q 8) |
| 7 | PT Boat | 37 | 30 | 10 | 12 | waypoint 1 | 113,249 (q 10) |
| 8 | PT Boat | 37 | 30 | 5 | 14 | waypoint 1 | 128,590 (q 5) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Once any ship spots you, all 8 armed ships (1, 2, 3, 4, 5, 6, 7, 8) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 4 of the 8. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 3 of the routes pass within 10,000 map units of (129,428, 59,330), quadrant 13 (ships 1, 3, 6). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 8 or more torpedoes for the 4 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7, 8 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **Mind the clock:** 60 minutes in all. The round trip on the diesels alone takes about 22 of them; Rapid Sub costs no mission time and cuts that to 2. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
