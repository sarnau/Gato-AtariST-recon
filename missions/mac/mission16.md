# Macintosh mission 16: Supply convoy from quadrant 5

[All missions](../README.md) · [Mechanics](../../MECHANICS.md) · [Strategy](../../STRATEGY.md)

**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's own missions: Mission › Mission 6 opens this slot in the Mac's Mission Creator, and Mission › Play my mission… plays it as "my mission 6" ([the editor](../../other-versions/mac/editor-and-protection.md#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 ([formats/other-versions.md](../../formats/other-versions.md#m-the-missions)). The record has the same layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.

## Orders

> JAPANESE CONVOY MOVING SUPPLIES TOWARD ISLAND IN QUADRANT 19 FROM QUADRANT 5. SEEK AND DESTROY.

## The goal

Sink **7** of the 7 enemy ships (all of them), by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 7 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 2; only 15 or more is a limit) |
| Enemy ships | 7: 2 PT Boats, 2 Destroyers, 1 Freighter, 1 Troop Carrier, 1 Tanker |
| Who attacks | 4: the PT boats and destroyers (Aggressive by default) |
| Offered | in the Macintosh version only: Play my mission… 6, and Radio new at every level |

## The map

![Mission 16 map](mission16.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 2, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 164,012 map units (3.3 quadrants) to its centre: some 12 minutes on the diesels at flank, or 1.2 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrant 5.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 5 → 10 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 19 | waypoint 8 | 115,351 (q 9) |
| 2 | PT Boat | 37 | 30 | 5 → 10 → 9 → 14 → 15 → 14 → 19 → 18 → 19 | 15 | waypoint 6 | 116,113 (q 9) |
| 3 | Destroyer | 45 | 35 | 5 → 10 → 9 → 14 → 15 → 14 → 19 → 18 → 13 → 14 → 19 | 14 | waypoint 8 | 117,305 (q 9) |
| 4 | Freighter | 43 | 20 | 5 → 10 → 9 → 14 → 15 → 14 → 19 → 20 → 19 | 13 | waypoint 6 | 115,472 (q 9) |
| 5 | Troop Carrier | 41 | 20 | 5 → 4 → 9 → 14 → 15 → 14 → 19 | 11 | waypoint 5 | 112,453 (q 9) |
| 6 | Tanker | 39 | 20 | 5 → 4 → 9 → 14 → 15 → 14 → 19 → 20 → 19 | 16 | waypoint 9 | 114,424 (q 9) |
| 7 | Destroyer | 45 | 35 | 5 → 4 → 9 → 14 → 15 → 14 → 19 → 14 → 19 | 19 | waypoint 12 | 115,544 (q 9) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Go for the unarmed ships first:** ship 5 (Troop Carrier, 41 hit points), ship 6 (Tanker, 39 hit points), ship 4 (Freighter, 43 hit points). They never attack. They keep to their routes until a ship spots you; then, for as long as the detection level is above zero (up to 5 minutes), any of them within 50,000 map units of the sub runs straight away from it at its own speed. Each counts as much as an escort.
- **Once any ship spots you, all 4 armed ships (1, 2, 3, 7) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You must sink **every** ship, escorts included, so expect to be hunted after the first torpedo: change depth by 14 ft or more and slip away before going back in.
- **Where to wait:** 7 of the routes pass within 10,000 map units of (185,503, 134,111), quadrant 9 (ships 1, 2, 3, 4, 5, 6, 7). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 14 or more torpedoes for the 7 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../../STRATEGY.md).
