# Mission 17: Bowfin's troop transports

[All missions](README.md) · [Mechanics](../MECHANICS.md) · [Strategy](../STRATEGY.md)

## Orders

> TOP SECRET. BOWFIN REPORTS MAJOR TROOP TRANSPORT BETWEEN QUADRANTS 16 AND 18. NO AGGRESSIVE CRAFT SIGHTED. ADVISE FULL SPEED SURFACE ATTACK. TEAM UP WITH REDFISH. REDFISH LEAVING FROM ISLAND IN QUADRANT 9.

## The goal

Sink **8** of the 8 enemy ships (all of them), by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 8 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 3; only 15 or more is a limit) |
| Enemy ships | 8: 1 PT Boat, 1 Destroyer, 6 Troop Carriers |
| Who attacks | 2: the PT boats and destroyers (Aggressive by default) |
| Offered | by New Mission only at level 6 and above, or Extra Missions |
| Macintosh version | mission 27, the same |

## The map

![Mission 17 map](mission17.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 7, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 122,038 map units (2.4 quadrants) to its centre: some 9 minutes on the diesels at flank, or 0.9 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 9, 16, 17.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 17 (stays put) | 2 | waypoint 1 | 84,431 (q 17) |
| 2 | Destroyer | 45 | 35 | 9 → 8 → 13 → 12 → 17 | 14 | waypoint 8 | 28,765 (q 13) |
| 3 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 19 → 18 → 19 | 16 | waypoint 6 | 98,125 (q 18) |
| 4 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 19 → 18 → 19 | 12 | waypoint 4 | 97,800 (q 19) |
| 5 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 19 → 18 | 14 | waypoint 6 | 95,782 (q 18) |
| 6 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 19 → 18 → 19 | 16 | waypoint 7 | 70,433 (q 18) |
| 7 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 19 → 18 | 14 | waypoint 6 | 72,021 (q 18) |
| 8 | Troop Carrier | 41 | 20 | 16 → 17 → 18 → 13 → 18 → 19 → 18 | 15 | waypoint 5 | 68,152 (q 13) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../MECHANICS.md#enemy-ships)).

**Ship 1 never gets under way.** Every waypoint of its route is within 2,000 map units of the one before, which counts as arrived, so it keeps turning on the spot at (99,990, 28,179), quadrant 17 until it hunts you or flees from you.

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Go for the unarmed ships first:** ship 8 (Troop Carrier, 41 hit points), ship 6 (Troop Carrier, 41 hit points), ship 7 (Troop Carrier, 41 hit points), ship 5 (Troop Carrier, 41 hit points), ship 4 (Troop Carrier, 41 hit points), ship 3 (Troop Carrier, 41 hit points). They never attack. They keep to their routes until a ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any of them within 50,000 map units of the sub runs straight away from it at its own speed. Each counts as much as an escort.
- **Once any ship spots you, all 2 armed ships (1, 2) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You must sink **every** ship, escorts included, so expect to be hunted after the first torpedo: change depth by 14 ft or more and slip away before going back in.
- **Where to wait:** 6 of the routes pass within 10,000 map units of (143,412, 40,905), quadrant 18 (ships 3, 4, 5, 6, 7, 8). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 16 or more torpedoes for the 8 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7, 8 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../STRATEGY.md).
