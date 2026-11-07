# Macintosh mission 19: Patrol boats

[All missions](../README.md) · [Mechanics](../../MECHANICS.md) · [Strategy](../../STRATEGY.md)

**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's own missions: Mission › Mission 9 opens this slot in the Mac's Mission Creator, and Mission › Play my mission… plays it as "my mission 9" ([the editor](../../other-versions/mac/editor-and-protection.md#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 ([formats/other-versions.md](../../formats/other-versions.md#m-the-missions)). The record has the same layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.

## Orders

> SEEK AND DESTROY JAPANESE PATROL BOATS PATROLLING ENEMY ISLANDS. ENEMY ALERTED TO ALLIED ACTIVITY.

## The goal

Sink **8** of the 8 enemy ships (all of them), by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 8 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 1; only 15 or more is a limit) |
| Enemy ships | 8: 8 PT Boats |
| Who attacks | 8: the PT boats and destroyers (Aggressive by default) |
| Offered | in the Macintosh version only: Play my mission… 9, and Radio new at every level |

## The map

![Mission 19 map](mission19.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 2, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 164,012 map units (3.3 quadrants) to its centre: some 12 minutes on the diesels at flank, or 1.2 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 4, 8, 9, 10, 13, 18, 19.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 8 → 9 | 10 | waypoint 1 | 78,418 (q 8) |
| 2 | PT Boat | 37 | 30 | 4 | 12 | waypoint 1 | 83,648 (q 4) |
| 3 | PT Boat | 37 | 30 | 13 → 8 → 13 → 14 → 13 | 12 | waypoint 1 | 70,492 (q 13) |
| 4 | PT Boat | 37 | 30 | 18 | 11 | waypoint 1 | 114,236 (q 18) |
| 5 | PT Boat | 37 | 30 | 19 → 14 → 19 → 18 → 19 → 18 | 20 | waypoint 1 | 107,260 (q 14) |
| 6 | PT Boat | 37 | 30 | 18 → 19 → 20 → 15 → 10 → 9 → 8 → 13 → 18 → 17 → 18 | 20 | waypoint 1 | 68,830 (q 8) |
| 7 | PT Boat | 37 | 30 | 9 → 4 → 3 → 8 → 9 → 14 → 9 | 17 | waypoint 1 | 68,531 (q 3) |
| 8 | PT Boat | 37 | 30 | 10 → 9 → 14 → 9 → 8 → 13 → 14 → 15 → 10 → 15 | 20 | waypoint 1 | 65,801 (q 13) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../../MECHANICS.md#enemy-ships)).

## Strategy for winning

- **You won't see the enemy on the charts.** This mission only comes up at level 6 or above, and ships are drawn on the quadrant chart only below level 6 (on the patrol area chart below level 3). Use this page's map, the radar and the periscope to find them.
- **Once any ship spots you, all 8 armed ships (1, 2, 3, 4, 5, 6, 7, 8) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You must sink **every** ship, escorts included, so expect to be hunted after the first torpedo: change depth by 14 ft or more and slip away before going back in.
- **Where to wait:** 6 of the routes pass within 10,000 map units of (155,944, 96,902), quadrant 14 (ships 1, 3, 5, 6, 7, 8). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 16 or more torpedoes for the 8 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6, 7, 8 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../../STRATEGY.md).
