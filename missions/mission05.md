# Mission 5: Two offensive convoys

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> TWO OFFENSIVE CONVOYS FROM QUADRANTS 5 AND 16 HEADED TO ALLIED QUADRANTS. PROTECT SUBTENDER. REPEAT PROTECT SUBTENDER.

## The goal

Sink **4** of the 6 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 4 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 1; only 15 or more is a limit) |
| Enemy ships | 6: 2 PT Boats, 4 Destroyers |
| Who attacks | 6: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 5, the same |

## The map

![Mission 5 map](mission05.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 5, 16.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 5 → 10 → 9 → 8 → 7 → 12 → 7 → 8 → 7 | 14 | waypoint 6 | 8,641 (q 7) |
| 2 | Destroyer | 45 | 35 | 5 → 10 → 9 → 8 → 7 | 12 | waypoint 5 | 16,423 (q 7) |
| 3 | Destroyer | 45 | 35 | 5 → 10 → 9 → 8 → 7 | 11 | waypoint 5 | 11,042 (q 7) |
| 4 | PT Boat | 37 | 30 | 16 → 17 → 12 → 7 → 6 → 7 → 6 | 18 | waypoint 12 | 34,859 (q 7) |
| 5 | Destroyer | 45 | 35 | 16 → 17 → 12 → 7 → 6 → 7 → 2 → 7 → 6 → 7 | 17 | waypoint 9 | 6,592 (q 7) |
| 6 | Destroyer | 45 | 35 | 16 → 17 → 12 → 7 → 2 → 3 → 2 → 7 → 2 | 19 | waypoint 12 | 26,301 (q 7) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

**The tender is in reach.** Ship 1 (PT Boat) passes 9,726 from it; Ship 2 (Destroyer) passes 424 from it; Ship 3 (Destroyer) passes 57 from it; Ship 4 (PT Boat) passes 283 from it; Ship 5 (Destroyer) passes 297 from it; Ship 6 (Destroyer) passes 102 from it within 20,000 map units of the tender's circuit: an enemy that close alerts the whole fleet to the tender, and one within 2,000 sinks it.

## Strategy for winning

- **Once any ship spots you, all 6 armed ships (1, 2, 3, 4, 5, 6) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 4 of the 6. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 6 of the routes pass within 10,000 map units of (66,357, 123,624), quadrant 7 (ships 1, 2, 3, 4, 5, 6). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 8 or more torpedoes for the 4 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
