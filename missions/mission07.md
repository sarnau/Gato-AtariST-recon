# Mission 7: Troop carriers

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> JAPANESE TROOP CARRIERS MOVING FROM QUADRANT 11 TO POSSIBLY QUADRANT 19 OR QUADRANT 4. INTERCEPT AND DESTROY TROOP CARRIERS AND ESCORTS.

## The goal

Sink **4** of the 5 enemy ships, by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 4 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 3; only 15 or more is a limit) |
| Enemy ships | 5: 2 Troop Carriers, 1 Freighter, 2 Destroyers |
| Who attacks | 2: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission at every level |
| Macintosh version | mission 7 (there: 5 ships required) |

## The map

![Mission 7 map](mission07.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrant 11.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | Troop Carrier | 41 | 20 | 11 → 12 → 13 → 8 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 19 | waypoint 10 | 17,482 (q 12) |
| 2 | Troop Carrier | 41 | 20 | 11 → 12 → 13 → 8 → 13 → 14 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 20 | waypoint 12 | 20,739 (q 13) |
| 3 | Freighter | 43 | 20 | 11 → 12 → 13 → 8 → 9 → 14 → 15 → 14 → 19 → 18 → 19 → 18 | 18 | waypoint 10 | 16,938 (q 12) |
| 4 | Destroyer | 45 | 35 | 11 → 12 → 13 → 8 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 20 | waypoint 10 | 18,338 (q 12) |
| 5 | Destroyer | 45 | 35 | 11 → 12 → 13 → 8 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 15 | waypoint 8 | 19,903 (q 12) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **Go for the unarmed ships first:** ship 3 (Freighter, 43 hit points), ship 1 (Troop Carrier, 41 hit points), ship 2 (Troop Carrier, 41 hit points). They never attack. They keep to their routes until a ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any of them within 50,000 map units of the sub runs straight away from it at its own speed. Each counts as much as an escort.
- **Once any ship spots you, all 2 armed ships (4, 5) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You need only 4 of the 5. Pick the easiest targets; there is no bonus for the rest.
- **Where to wait:** 5 of the routes pass within 10,000 map units of (98,626, 98,626), quadrant 12 (ships 1, 2, 3, 4, 5). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 8 or more torpedoes for the 4 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
