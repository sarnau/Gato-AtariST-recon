# Macintosh mission 14: Indianapolis, second version

[All missions](../README.md) · [Mechanics](../../MECHANICS.md) · [Strategy](../../STRATEGY.md)

**Only in the Macintosh version.** Records 11–20 of the Mac's `Mission File` are the player's own missions: Mission › Mission 4 opens this slot in the Mac's Mission Creator, and Mission › Play my mission… plays it as "my mission 4" ([the editor](../../other-versions/mac/editor-and-protection.md#the-mission-creator)). The disk ships with this one in the slot, built with the same editor as the built-in missions. The ST has no editor and took only the Mac's missions 1–10 and 21–30 ([formats/other-versions.md](../../formats/other-versions.md#m-the-missions)). The record has the same layout as the ST's `M`, so it is described here with the ST's rules, map and timings; the sub starts where the Mac's `Game0` puts it, at (75,000, 155,000) in quadrant 2.

## Orders

> URGENT. USS INDIANAPOLIS REPORTS MAJOR DAMAGE FROM ENEMYATTACK. REQUEST RESCUE OF SURVIVORS IN QUADRANT 16.

## The goal

Sink **6** of the 6 enemy ships (all of them), by torpedo or mine. The game counts sunk ships only: it does not check where they go down, so quadrant 19 in the orders is where the convoy is heading, not a condition. Then **return to the allied area**, quadrants 1, 2, 6 or 7 in the south-west, to complete the mission.

| | |
|---|---|
| Category | Destroy |
| Required | 6 ships sunk |
| Target quadrant | 19 |
| Time limit | none (the time byte is 1; only 15 or more is a limit) |
| Enemy ships | 6: 4 PT Boats, 2 Destroyers |
| Who attacks | 6: the PT boats and destroyers (Aggressive by default) |
| Offered | in the Macintosh version only: Play my mission… 4, and Radio new at every level |

## The map

![Mission 14 map](mission14.svg)

North is up, as on the game's patrol area chart. The target quadrant is outlined in yellow and the allied area is green. Islands are brown, with their shallows in pink. Each enemy route starts at the numbered dot (the ship slot) and is drawn with arrows in the direction of travel; a thin dashed line is the leg back to the waypoint the route loops to. The sub starts at the black triangle in quadrant 2, and the green dashed loop is the sub tender's fixed circuit.

Quadrant 19 lies north-east of the start, about 164,012 map units (3.3 quadrants) to its centre: some 12 minutes on the diesels at flank, or 1.2 with Rapid Sub. It holds an island at about (170,614, 25,007), with 302 chart pixels of shallows round it. The enemy ships start in quadrants 16, 17.

| Slot | Class | Hit points | Own speed | Route through quadrants | Waypoints | Then loops to | Closest to the start |
|---:|---|---:|---:|---|---:|---:|---:|
| 1 | PT Boat | 37 | 30 | 16 → 17 → 16 | 10 | waypoint 1 | 123,442 (q 16) |
| 2 | PT Boat | 37 | 30 | 16 (stays put) | 1 | waypoint 1 | 133,793 (q 16) |
| 3 | PT Boat | 37 | 30 | 17 (stays put) | 1 | waypoint 1 | 131,122 (q 17) |
| 4 | Destroyer | 45 | 35 | 16 → 11 → 12 → 17 → 16 | 14 | waypoint 1 | 99,354 (q 12) |
| 5 | Destroyer | 45 | 35 | 17 → 12 → 13 → 12 → 17 | 10 | waypoint 1 | 72,294 (q 12) |
| 6 | PT Boat | 37 | 30 | 17 (stays put) | 1 | waypoint 1 | 139,262 (q 17) |

Hit points and speeds are what `ship_init` gives each class; the ship's name comes from the name list when the mission starts, and a class whose names are used up takes a name, and the class, from the next one ([MECHANICS.md](../../MECHANICS.md#enemy-ships)).

**Ship 2 never gets under way.** Every waypoint of its route is within 2,000 map units of the one before, which counts as arrived, so it keeps turning on the spot at (8,181, 39,087), quadrant 16 until it hunts you or flees from you.

**Ship 3 never gets under way.** Every waypoint of its route is within 2,000 map units of the one before, which counts as arrived, so it keeps turning on the spot at (61,812, 24,543), quadrant 17 until it hunts you or flees from you.

**Ship 6 never gets under way.** Every waypoint of its route is within 2,000 map units of the one before, which counts as arrived, so it keeps turning on the spot at (88,173, 16,362), quadrant 17 until it hunts you or flees from you.

## Strategy for winning

- **Once any ship spots you, all 6 armed ships (1, 2, 3, 4, 5, 6) head for the spot where you were seen**, wherever they are on the map, until the detection level has decayed to zero (5 minutes). Attack before they know where you are.
- You must sink **every** ship, escorts included, so expect to be hunted after the first torpedo: change depth by 14 ft or more and slip away before going back in.
- **Where to wait:** 2 of the routes pass within 10,000 map units of (61,812, 65,675), quadrant 12 (ships 4, 5). Wait there deep and quiet (power off or throttle 1 on the battery, below the depth in [the sound table](../../MECHANICS.md#how-ships-spot-the-sub)) and come up to periscope depth to fire as they come towards you.
- **Count on one torpedo per ship only at level 0.** Above it a hit does less (measured: 22–69 at level 5, mostly 10–30 at level 9, against 37–45 hit points), so bring 12 or more torpedoes for the 6 you need at the higher levels, and fire from different tubes: a tube stays busy for the torpedo's whole run.
- Ships 1, 2, 3, 4, 5, 6 loop on their routes, so a missed chance comes round again.
- **Mines count as kills** in a Destroy mission: a line of mines across a busy stretch of route sinks whatever runs into it. The default loadout has 10 mines; you need to load tubes with them on the map screen's mine-control panel.
- **No time limit:** take it slowly. Resupply at the tender (within 10,000 map units of it, shallower than 20 ft) whenever torpedoes, fuel or the battery run low.
- On the way back, Rapid Sub becomes available again once the detection level has decayed (about a minute after the last sighting). The mission completes the moment you cross into quadrant 1, 2, 6 or 7.

General advice for every mission, and the numbers behind it, is in [STRATEGY.md](../../STRATEGY.md).
