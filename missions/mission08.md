# Mission 8: Nerka

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> US SUBMARINE NERKA DESTROYED IN QUADRANT 13. RESCUE ANY SURVIVORS. ENEMY SHIPS STILL IN AREA. SINK TANKER THAT WAS SUB'S TARGET ALONG WITH ESCORTS.

## The goal

Sink **4** of the 8 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 13 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 4 ships sunk |
| Target quadrant | 13 |
| Time limit | 75 units of 3,600 frames: 75 minutes at 60 Hz, 90 at 50 Hz |
| Enemy ships | 8: 5 PT Boats, 2 Destroyers, 1 Tanker |
| Who attacks | 7: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 8 (there: a Rescue mission) |

## The map

![Mission 8 map](mission08.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 13 lies north-east of the start, about 51,413 map units (1.0 quadrants) to its centre: some 4 minutes on the diesels at flank, or 0.4 with Rapid Sub. It holds an island at about (124,958, 73,874), with 322 chart pixels of shallows round it. The enemy ships start in quadrants 13, 14, 16, 18, 19.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 16 | 12 | waypoint 1 | 97,204 (q 16) |
| 2 | PT Boat | 37 | 30 | 18 | 13 | waypoint 1 | 70,890 (q 18) |
| 3 | PT Boat | 37 | 30 | 13 | 16 | waypoint 1 | 35,560 (q 13) |
| 4 | PT Boat | 37 | 30 | 19 | 19 | waypoint 1 | 101,859 (q 19) |
| 5 | Destroyer | 45 | 35 | 18 → 19 → 20 → 15 → 10 → 9 → 10 → 5 | 20 | waypoint 12 | 99,395 (q 18) |
| 6 | Tanker | 39 | 20 | 19 → 18 → 19 → 20 → 15 → 10 → 9 → 10 → 5 → 4 → 5 | 19 | waypoint 10 | 93,480 (q 19) |
| 7 | PT Boat | 37 | 30 | 14 → 13 → 18 → 19 → 14 → 15 → 10 → 9 → 4 → 5 | 17 | waypoint 9 | 71,192 (q 13) |
| 8 | Destroyer | 45 | 35 | 19 → 18 → 19 → 20 → 15 → 10 → 9 → 10 → 5 → 4 → 5 | 16 | waypoint 10 | 95,927 (q 19) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Go for the unarmed ships first:** ship 6 (Tanker, 39 hit points). They never attack. They keep to their routes until a ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any of them within 50,000 map units of the sub runs straight away from it at its own speed. Each counts as much as an escort.
- **Once any ship spots you, all 7 armed ships (1, 2, 3, 4, 5, 7, 8) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 4 of the 8. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 6 of the routes pass within 10,000 map units of (150,894, 41,814), quadrant 19 (ships 2, 4, 5, 6, 7, 8). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 8 or more torpedoes for the 4 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7, 8 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **Mind the clock:** 75 minutes in all. The round trip on the diesels alone takes about 12 of them; Rapid Sub costs no mission time and cuts that to 1. Reports and full-page messages count against the clock even though the game stands still behind them.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
