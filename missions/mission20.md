# Mission 20: Vessels to quadrant 19

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> ENEMY VESSELS MOVING TO QUADRANT 19. PROBABLE ANTI-SUB ACTIVITIES. SEEK AND DESTROY.

## The goal

Sink **2** of the 8 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 2 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 1; only 15 or more is a limit) |
| Enemy ships | 8: 8 PT Boats |
| Who attacks | 8: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission only at level 6 and above, or Extra Missions |
| Macintosh version | mission 30 (there: 5 ships required) |

## The map

![Mission 20 map](mission20.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 3, 4, 16.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 16 → 11 → 16 → 17 → 18 → 19 → 18 → 13 → 18 → 19 → 14 → 13 | 19 | waypoint 13 | 65,284 (q 13) |
| 2 | PT Boat | 37 | 30 | 16 → 17 → 18 → 19 → 18 → 13 → 18 → 17 → 18 → 17 | 15 | waypoint 8 | 63,792 (q 13) |
| 3 | PT Boat | 37 | 30 | 16 → 17 → 18 → 13 → 14 → 19 → 18 → 17 | 13 | waypoint 5 | 62,544 (q 13) |
| 4 | PT Boat | 37 | 30 | 16 → 17 → 12 → 13 → 18 → 19 → 18 → 17 | 14 | waypoint 6 | 62,199 (q 12) |
| 5 | PT Boat | 37 | 30 | 4 → 3 → 4 → 9 → 14 → 13 → 18 → 19 → 14 | 13 | waypoint 7 | 67,130 (q 14) |
| 6 | PT Boat | 37 | 30 | 4 → 9 → 14 → 13 → 18 → 19 → 14 → 13 → 19 → 18 → 19 | 14 | waypoint 8 | 71,129 (q 13) |
| 7 | PT Boat | 37 | 30 | 3 → 4 → 9 → 14 → 15 → 20 → 19 → 18 → 19 → 14 → 13 → 14 | 16 | waypoint 6 | 60,218 (q 13) |
| 8 | PT Boat | 37 | 30 | 3 → 4 → 9 → 14 → 19 → 18 → 19 → 14 | 14 | waypoint 5 | 73,011 (q 14) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Once any ship spots you, all 8 armed ships (1, 2, 3, 4, 5, 6, 7, 8) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 2 of the 8. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 8 of the routes pass within 10,000 map units of (147,307, 51,273), quadrant 13 (ships 1, 2, 3, 4, 5, 6, 7, 8). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 4 or more torpedoes for the 2 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7, 8 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
