# How Gato plays: mechanics from the code

This describes the rules that `GATO.PRG` (Atari ST, 1986) enforces. It is based on the routines named below, the data layouts in [FORMATS.md](FORMATS.md), and the shipped missions and save games. Addresses are offsets in the program's text segment. [PC_MANUAL.md](PC_MANUAL.md) lists every point where the PC manual's rules differ from these.

## The map

- The theatre is a **5 × 4 grid of 20 quadrants**, each 50,000 map units square: 250,000 × 200,000 overall.
- Y grows downward (south): heading 0 moves the sub up the screen and decreases Y. Quadrants are numbered left to right **from the bottom row**:

  > quadrant = (3 − ⌊Y ÷ 50,000⌋) × 5 + ⌊X ÷ 50,000⌋ + 1  *(mission_tick, 0x86D0)*

  The patrol area chart agrees: it draws quadrant 2's island in its bottom row and quadrant 16's in its top row *(draw_patrol_chart, draw_quadrant_chart)*.
- Both oddities come from the MS-DOS original: its coordinates are the ST's ÷ 10, with Y running north, so its quadrant 1 is naturally the bottom-left one. The Macintosh version, which the ST was ported from, turned Y round and multiplied by 10 but kept the numbering, and the ST code still works in map units ÷ 10 for distances and courses ([formats/other-versions.md](formats/other-versions.md#the-map)).
- **Allied waters are quadrants 1, 2, 6 and 7**, the bottom-left (south-west) corner. After a successful task you have to bring the sub back there to finish the mission *(0x87E4)*.
- At startup the game loads `GAME0`, which puts the sub at (91,500, 114,000), in **quadrant 7**. Starting a new mission doesn't move the sub.
- The on-screen map divides X by 727 (then adds 22) and Y by 1,590, so a medium-resolution pixel is much wider in map units than it is tall. Two routines use slightly different X factors (720 and 721); see [BUGS.md](BUGS.md#three-different-map-scales).
- **Terrain** comes from the colour of the map picture `P.1` under that pixel *(island_at)*: colour 3 is `TERRAIN_SHOAL` (the shallows round an island), colour 0 is `TERRAIN_LAND`, colours 1 and 2 are `TERRAIN_WATER`.

To see where every mission's enemies start and go, run `python3 tools/gato_maps.py extracted/GATO decoded/maps`. The starting quadrants agree with the orders: mission 6's convoy leaves quadrant 5, mission 7's troop carriers quadrant 11, and mission 14's supply ships quadrant 10. [missions/](missions/README.md) has a page for each mission, with a map that also shows the islands, their shallows and the tender's circuit.

## Missions and how they are won

Each mission header ([FORMATS.md](formats/M.md#mission-header-264-bytes-missionheader)) sets a **category**, a **number required**, a **target quadrant** and a **time byte**. The game checks success every tick.

| Category | Success condition | Message |
|---|---|---|
| **Destroy** (`MISSION_DESTROY`, 1) | Ships sunk (by torpedo or mine) equals the number required, **or** reaches the mission's ship count | "Required number of ships have been sunk." *(ship_hit, 0xCEF0)* |
| **Mine** (`MISSION_MINE`, 3) | Mines laid equals the number required: 8 in all three mining missions | "Mines laid successfully" then "Return to allied area." *(mines_update, 0x4470)* |
| **Rescue** (`MISSION_RESCUE`, 2) | The sub is in the **target quadrant**, shallower than depth 1,500, and over `TERRAIN_SHOAL`, the shallows round an island | "Rescue successful." *(mission_tick, 0x8742)* |

After any success, Destroy included, the game says "Return to allied area" and sets `g_progress.task_done` to `TASK_DONE`. The mission is complete ("Congratulations, mission complete", *mission_complete*) once the sub is back in quadrants 1, 2, 6 or 7, still within the time limit if there is one. Only mines in the **target quadrant** count toward a Mine mission, and a mine counts only once it has armed (see [Mines](#mines)).

**Played in Hatari** from orders to Growler's Flag, at level 0: Mission › New Mission gave mission 8 (*Nerka*, Destroy, 4 ships required, time limit 75). The approaches were shortened by moving the sub in memory to 1,500 map units south of each target, heading north; everything else was the game's own. Esc opened the bow doors, and tubes 1–4 each sank a ship with one torpedo (two PT boats, the tanker *Genyo Maru* and a destroyer), the column of water rising in the periscope view ([screenshots/torpedo-hit.png](screenshots/torpedo-hit.png)). After the fourth, `g_progress.mission_count` was 4 and the game showed "Required number of ships have b" and "Return to allied area." Sailing west on the diesels across the line into quadrant 7 brought "Congratulations, mission comple" at once; `destroy_done` became 1 and the header's accomplished byte 1. Growler's Flag then read "Destroy : 1 … You have completed 1 mission", and the Captain's Log listed the four ships with their tonnage (12,755 in all) in name-table order, not the order they were sunk ([screenshots/captains-log.png](screenshots/captains-log.png)). No ship fired back during the attack; at level 0 the ships have no guns.

**The other two kinds were played in Hatari too** (`tools/hatari_play.py rescue` and `mine`, level 0; New Mission was made to pick the wanted mission by copying it over missions 1–15 in a work copy of `M`, and the sub was moved in memory for the approach and the return):

- **Rescue**, mission 2 (quadrant 10, limit 45). The sub came in from the east on the diesels at throttle 2, surfaced. On the first pass over the island's shoal `g_status.aground` went to 1 and the game showed "Rescue successful." and "Return to allied area" ([screenshots/rescue-successful.png](screenshots/rescue-successful.png)), 9,310 frames into the mission. Crossing west into quadrant 7 brought "Congratulations, mission comple", and Growler's Flag read "Rescue : 1". The enemy ships had been removed for the approach; the success check doesn't involve them.
- **Mine**, mission 14 (quadrant 19, no time limit). The loadout dialog came up after the orders; 19:10 gave 10 mines and 19 torpedoes. On the map screen, clicking tubes 1–8 on the mine-control panel loaded them with mines ("MINES LEFT 2", and the tube buttons on the control panel turned to M, [screenshots/mine-control.png](screenshots/mine-control.png)). At 40 ft on the battery, throttle 1, with both doors open, keys 1–8 laid eight mines a little apart in quadrant 19. The fuses ran down by `g_ship_dt` per pass; under Rapid Sub all eight armed within 1,000 frames, `g_progress.mission_count` went from 0 to 7 to 8 between two samples, and the game showed "Mines laid successfully" ([screenshots/mines-laid.png](screenshots/mines-laid.png)) and "Return to allied area." Back in quadrant 7 the mission was complete, and Growler's Flag read "Mine : 1".

**Which mission you get.** Mission › New Mission picks one at random from the frame counter: from missions 1–15 below level 6, and from all 20 at level 6 and above. So missions 16–20 only come up on the harder levels. Mission › Extra Missions first asks for the additional missions disk (it looks for a file `SEANH`), then picks from all 20 *(handle_menu_command, extra_missions_dialog)*. A Mine mission also shows the torpedo/mine loadout dialog when it starts *(start_mission)*.

### The clock

- The mission clock (`g_progress.mission_clock`) counts **screen frames** (the VBL counter that `TickCount` reads), not game time: Rapid Sub doesn't speed it up, and it stops while the game is suspended *(mission_tick)*. It does **not** stop while a report, alert or full-page message is open: the simulation waits, but when play resumes `mission_tick` adds all the frames that went by, so reading reports costs mission time. The detection level decays by the same amount.
- The time byte is a limit **only when it is 15 or more** (30, 45, 60 or 75). The Reports › TimeLeft box calls it minutes, and the limit is 3,600 frames per unit, which is one minute at 60 Hz (72 s at 50 Hz). Past it, "Your mission time has expired." appears and the TimeLeft item is greyed out *(0x864E)*.
- When the byte is **1–3, the mission has no time limit**: the clock doesn't advance and the success checks skip the deadline. That applies to missions 4–7, 14, 17, 19 and 20, which are mostly convoy and escort jobs.
- Every success check also requires the clock to be under the limit (when there is one). A rescue completed after the deadline doesn't count. **Seen in Hatari** (`tools/hatari_play.py timeout`): in mission 2 the clock passing 45 × 3,600 brought "Your mission time has expired." ([screenshots/time-expired.png](screenshots/time-expired.png)) and greyed out Reports › TimeLeft ([screenshots/timeleft-greyed.png](screenshots/timeleft-greyed.png)); reaching the rescue shoal afterwards left `task_done` at 0. Nothing else happens: the mission simply can't be won any more, and New Mission starts another.

## Enemy ships

Every mission has 5–8 enemy ships, in ship slots 1–8. Each follows a fixed route of 2–20 waypoints from the mission file. A ship moves on to the next waypoint once within 200 (map units ÷ 10) of it, and after the last one goes back to the route's loop waypoint *(ship_move)*.

| Class | Name pool (SHIPLIST) | Own speed | Armed | Hit points (+31) |
|---|---|---:|:---:|---:|
| PT Boat | 45–64 (`T14 #538` …) | 30 | yes | 37 |
| Destroyer | 65–88 (`Akigumo` …) | 35 | yes | 45 |
| Freighter | 0–24 | 20 | no | 43 |
| Troop Carrier | 35–44 | 20 | no | 41 |
| Tanker | 25–34 | 20 | no | 39 |

- **The "Armed" column** is a flag (`ShipArmament`) that `ship_init` sets, but nothing in the game reads it. Whether a ship attacks depends only on the Aggressive setting for its class (see below).
- **Names:** a ship takes the first name in its class's pool that hasn't been used yet. Names of sunk ships stay used across missions through the 89-entry `g_name_used` table in the save file (it holds the date sunk), so the same hulls aren't sunk twice. When a pool runs out the search carries on into the next pool, wrapping from the end of the list to the start, and **the ship takes the class of the name it gets**: a mission's PT boat can turn into a destroyer *(assign_ship_name, ship_class_from_name_index, 0x126D4)*.
- **Too many ships:** if 80 or more of the 89 names are taken, a new mission isn't started and "You sunk the entire enemy fleet" appears instead *(start_mission, 0x11FCE)*.
- **Movement:** each tick the movement routine *(ship_move, 0x603E)* steers every ship toward its next waypoint, working in map units ÷ 10 *(course_to, 0x6A4C)*. A ship turns by 2 × (Cruise Speed + 3) × `g_ship_dt` hundredths of a degree per move, where `g_ship_dt` is the frames since the last move, at most 20 (× 10 under Rapid Sub). The turn is never cut short at the target course, so a ship zigzags around it for ever ([BUGS.md](BUGS.md#ships-zigzag-around-their-course)). When a ship finds itself on `TERRAIN_SHOAL`, it heads straight away from the island in its quadrant instead *(island_at, 0xA5B8)*.
- **Speed:** a ship normally moves at **Cruise Speed + 3 + level**, where Cruise Speed is the Ship Settings choice (8, 10 or 24); the step per frame is ((level + speed) × 3,500 + 5,000) ÷ 10,000 map units. A ship hunting or fleeing the sub (below) uses **its own speed from the table + 8 + level** instead *(ship_move)*. The Battle Speed buttons don't affect movement at all (see [Ship Settings](#ship-settings)).
- **Detected sub:** once the sub is detected, ships whose class is ticked **Aggressive** in Ship Settings head for its **last known position** at their own speed and attack (see [Combat](#combat)). By default those are the PT boats and destroyers. A ship that isn't aggressive and is within 5,000 of the sub turns directly away from it at its own speed; farther away it keeps to its route *(0x62A6)*.
- **Sub tender:** ship slot 0 is always your sub tender (`SUB_TENDER`, class 5, 45 hit points) on a fixed 7-waypoint route. The game sets it up itself *(init_tender)*; it isn't in `M`. The route is (4,362, 147,870), (63,976, 198,750), (90,875, 201,930), (95,237, 152,640), (23,264, 103,350), (1,454, 104,940), (1,454, 138,330), looping back to the first: a circuit through quadrants 6 and 2, inside the allied area. The third point lies 1,930 map units **below the bottom edge of the map** (Y runs to 200,000), where the quadrant formula gives −3; the patrol chart still draws the tender there, on its bottom rows. *(From the code; the tender was not watched going there.)* An enemy within 2,000 of the tender alerts the fleet: detection goes to 18,000 with the tender as the last known position. Within 200 it sinks the tender, with "MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK" *(ship_detect_sub, 0x548A)*. See [Resupply](#resupply).
- **Map display:** enemy ships are only drawn on the main screen's quadrant chart below level 6, and on the patrol area chart below level 3; the tender is always drawn *(end of ship_move)*. The MS-DOS manual gives the same limits: the quadrant chart at level 5 or lower, the patrol area chart below level 3. Armed mines are drawn on the patrol area chart below level 3 too *(mines_update)*.

### Ship Settings

The Ship Settings dialog *(ship_settings_dialog, 0x9F52)* has several bugs:

- **The Tanker row's Battle Speed buttons write the PT Boat byte** *(handler 0xA1A6)*. Choosing a tanker battle speed changes the PT boats' value instead, and the tanker byte stays at its saved value of 0.
- That matters less than it looks, because **the Battle Speed bytes (`g_ship_settings.battle_speed`) are never used for movement**. Their only reader is the Radar Operator's report, which gives the nearest contact's speed as level + battle speed once the sub is detected *(sonar_report, 0x11C5C)*. So tankers report a speed equal to the level: their byte is 0 in the ST's saves (15 in the Macintosh version's), and the bug keeps the dialog from ever changing it.
- **Turn Rate** (`g_ship_settings.turn_rate`) is stored and saved but never read.
- **Cancel clears every Aggressive box:** the dialog zeroes all five `g_ship_settings.aggressive` flags before it looks at which button closed it, and only OK sets them again. After a Cancel, no ship attacks.

## The submarine

| Resource | Full | Warning | Out |
|---|---:|---|---|
| Battery | 1,000,000 | "Battery low" at 50,000 or below | "Battery dead" at 0 |
| Fuel (diesel) | 400,000 | "Fuel low" at 50,000 or below | "Fuel empty" at 0 |
| Oxygen | about 100,000 | "O2 low" at 10,000 or below | "You expired due to the lack of oxygen" |

- **Propulsion** is `PROP_ELECTRIC` (0), `PROP_OFF` (1) or `PROP_DIESEL` (2) *(state 0x4A6)*. Diesels need the sub shallower than Diesel Depth × 1,000 + 100, some fuel and an intact engine room *(click_power_buttons)*; they also recharge the battery. Diving below Diesel Depth × 1,000 cuts the power *(sub_depth, 0x4030)*, as the manual warns. An empty battery or fuel tank, or damage to the battery or engine room, does the same. `GAME0`, the startup save, has the power off.
- **Depth** is stored in hundredths of a foot. That makes the numbers line up with the manual and the real boat: oxygen is used below 21 ft (2,100), the diesels need 20 ft or less (Diesel Depth 2 × 1,000), the radar works above 46 ft (4,600), and "extreme pressure" starts at 300 ft (30,000), the Gato class's test depth.
- **Periscope:** the view works only at depth 5,100 or less and while the periscope isn't damaged. Raised between 2,000 and 5,000, it makes the sub easier to spot *(state 0x40E, ship_detect_sub)*. Raised deeper than 14 ft (1,400) it also costs 5% of speed *(sub_speed)*.
- **Depth** 0 means surfaced. From 30,000 (300 ft) the Executive Officer reports "Extreme Pressure on hull". Rescues need a depth under 1,500.
- **Detection** (`g_status.detection`) is a single level. Above 9,000 the report is "We've been detected"; above 0 it is "We might have lost them". The main loop subtracts the frames elapsed every tick *(mission_tick, 0x8644)*, so it decays. Whenever a ship spots the sub, it jumps back to 18,000 and the sub's position and depth become the **last known position**. See [How ships spot the sub](#how-ships-spot-the-sub).
- **Damage** has a hull level (1–19 "lightly damaged", 20–29 moderate, 30–39 heavy, 40+ extreme) and 14 system flags, including fuel leaking, battery, rudder and dive planes; see [Damage to the sub](#damage-to-the-sub). With the fuel-tank flag set, an extra drain of Fuel setting × time is applied *(sub_power, 0x3DC6)*.
- **Power use:** on electric the battery drains by (Battery setting + 3) × \|throttle + 1\| per time unit, so a stopped sub still uses some and reverse uses none ([BUGS.md](BUGS.md#backing-up-on-the-battery-costs-nothing)). On the diesels fuel drains by (Fuel setting + \|throttle\| − 1) × time ÷ 2 and the battery charges by (Battery setting + 1) × 20 × time up to 1,000,000 *(sub_power)*. [Timing](#timing) has the rates in real time.
- **Speed:** the target speed is throttle × 495, less 50% on the battery, 10% with the doors open at the end the sub is moving towards and 5% with the periscope raised below 14 ft. The speed moves towards it by time × Acceleration (speeding up) or time × (Acceleration + 1) (slowing down) and is never clamped, so it swings round the target; under Rapid Sub the swing is large enough to reverse a slow sub ([BUGS.md](BUGS.md#rapid-sub-makes-the-speed-jump-around-its-target)) *(sub_speed)*.
- **Oxygen:** below 21 ft it falls by the Oxygen setting × time; at 21 ft or shallower it refills by (setting + 6) × time up to 100,000. The crew dies when a step takes it below 0; a supply that lands on exactly 0 lasts for ever ([BUGS.md](BUGS.md#oxygen-that-runs-out-exactly-at-zero-never-runs-out)) *(sub_oxygen)*. When the sub is lost, "Start a New Game?" › OK reloads `GAME0` and asks for the loadout; Cancel quits to the desktop.
- **Running aground:** on `TERRAIN_SHOAL` or `TERRAIN_LAND` the sub's speed is quartered and it can't dive *(g_status.aground, sub_speed, sub_depth)*. On `TERRAIN_LAND` the sub is lost. To get free, drive off the shoal at the reduced speed; nothing else frees the sub.
- **Settings:** the Submarine Settings dialog stores each choice as 1, 2 or 3 in the 11-byte `g_sub_settings`, and the game uses that number as a multiplier:
  - Diesel Depth × 1,000
  - Hull Strength × 180
  - Battery, Fuel and Oxygen scale their consumption
  - Turn Rate, Dive Rate and Acceleration scale the handling. The sub turns by (Turn Rate × 10 + 5) × rudder × speed × time ÷ 10,000 hundredths of a degree, so it **only turns while it moves**, faster at higher speed, and the other way round when backing *(sub_turn, 0x3B72)*
  - one more byte, `torpedo_speed`, is not in the dialog and stays at 2; two bytes are unused

  **There's a bug in the dialog:** for Turn Rate, "Medium" stores 3 and "Fast" stores 2. Choosing "Fast" therefore gives you medium turning, and "Medium" gives you the fastest *(sub_settings_dialog, jump table at 0x9D8E)*.

## Combat

### How ships spot the sub

Every live enemy ship checks every tick *(ship_detect_sub, 0x548A)*. Distances are in map units ÷ 10, and depth in hundredths of a foot.

**By sound.** Only a ship within 4,500 of the sub counts, measured in three dimensions (horizontal distance and depth ÷ 10). It works out

> noise = |throttle| × engine × 62 + random(0–100) + level × 20

where engine is 0 with the power off, 1 on electric and 2 on diesels. The sub is heard when noise × 4,500 ÷ distance reaches **780**. So a stopped sub, or one with the power off, is quiet apart from the random term and the level. Diesels are twice as loud as electric, and noise falls off with distance.

**By sight**, checked only if the sub wasn't heard. Only a ship within 2,500 horizontally, with the sub shallower than 45 ft, counts:
- At periscope depth (the code tests 20–50 ft, so 20–45 ft here) with the periscope up, visibility is 200.
- At 20 ft or less, visibility is 200 + (2,000 − depth) ÷ 7: about 485 on the surface.
- Otherwise it is 0.

The score is (visibility + speed ÷ 28 + random(0–150) + level × 20) × 2,500 ÷ distance, **halved at night** (Settings › Night time). The sub is seen at **900**.

Either way, detection jumps to 18,000 and the position and depth are recorded. Being heard also sounds the alarm, at most once every 240 time units. Both checks use XBIOS `Random`, as do depth-charge and pressure damage; gunfire and the mission choice use the frame counter.

**Measured in Hatari** (`tools/hatari_play.py detect`): the game was stopped at the two comparisons (0x5688 for sound, 0x5858 for sight) with a ship at set distances from the sub, and the score was logged with both positions, the depth, throttle, power and level as the game had them. Every score, about 200 a run (a log entry whose lines got interleaved with the next stop's is skipped), over six set-ups (power off on the surface and at level 5; battery, throttle 2, at 50 ft; diesels flank; periscope up at 30 ft; surfaced at night), matched the formulas above for some value of the random term, once the distance was taken with the game's own square root ([BUGS.md](BUGS.md#the-square-root-is-often-one-short)). Whether the ship then had the sub detected followed the 780 and 900 thresholds:

| Set-up | Formula range | Seen in Hatari (ship at … ÷ 10 map units) |
|---|---|---|
| Stopped, power off, surfaced, level 0 | heard within 577; seen within 1,347–1,763 | seen every time at 400, 800 and 1,200; never at 2,000 |
| Stopped, power off, 30 ft, level 5 | heard within 577–1,153 (3-D) | heard 5 of 6 at 600; never at 1,200 |
| Battery, throttle 2, 50 ft, level 0 | heard within 715–1,292 (3-D) | heard 5 of 14 at 800; never at 1,500 |
| Diesels, throttle 4, surfaced, level 0 | heard within 2,861–3,438 | heard every time at 2,000, 2 of 5 at 3,000, never at 4,400 |
| Periscope up, 30 ft, level 0 | seen within 555–972 | seen every time at 500, 4 of 5 at 700, never at 900 |
| Surfaced at night, level 0 | seen within 673–882 | seen every time at 600; never at 900 |

**Depth hides you from the sound check.** The depth goes into the distance as depth ÷ 10, and depth is in hundredths of a foot, so every foot counts as 10 units. A ship right overhead is then at least depth ÷ 10 away, and below the depth in feet of one tenth of the hearing range the sub can't be heard at all:

| Power and throttle | Level 0 | Level 5 | Level 9 |
|---|---:|---:|---:|
| Power off, or stopped | 58 ft | 116 ft | 162 ft |
| Battery, throttle 1 | 94 ft | 152 ft | 198 ft |
| Battery, throttle 2 | 130 ft | 187 ft | 234 ft |
| Battery, throttle 4 | 201 ft | 259 ft | 305 ft |

Below 45 ft the sub can't be seen either, so deeper than these figures no ship can find it.

**In practice:**
- Keep the throttle low, or run on electric rather than diesels, near enemy ships.
- Don't loiter at periscope depth with the periscope up, or on the surface, within 2,500 of a ship.
- Night roughly halves how far away you can be seen.
- Every level adds 20 to both scores. Even a stopped sub can be heard close up: within about 575 at level 0 and about 1,600 at level 9.

### Torpedoes

- The sub has **10 tubes**: 1–6 in the bow, 7–10 in the stern. A torpedo leaves on the sub's heading, or the reverse for a stern tube, and moves 14 map units per time unit *(torpedo_update)*. The torpedo speed setting sets its **run time**, 1,350 × the setting; no dialog sets it, so it is always 2, a run of 2,700 time units or about 37,800 map units *(launch_torpedo, 0x465A)*.
- A tube fires only if its end's doors are open (`DOORS_OPEN`) and its last torpedo's run time has expired, even if that torpedo already hit something. A tube loaded with a mine (`LOAD_MINE`, set on the mine control panel, one mine per tube) lays the mine instead, and is busy for 3,000 time units afterwards *(handle_torpedo_panel_click, 0xF416 → lay_mine, 0x7EAE)*.
- Every launch takes one from the torpedo count, and a tube won't launch with the count at 0. The loadout trades torpedoes for mines, two mines per torpedo: 24:0 up to 19:10. All the saves hold 19 torpedoes and 10 mines.
- Tubes fire only above depth 6,000.

### Mines

A laid mine records the sub's position and a 7,200-unit fuse *(lay_mine)*; the fuse counts scaled time, so it runs ten times faster under Rapid Sub. It is harmless until the fuse runs out; then it is live for ships and for the sub alike *(mines_update, resolve_ship_contacts, sub_update)*. A live mine sinks any ship within ±91 (map units ÷ 10, a square), and the ship counts as a kill. It destroys the sub if the sub passes within ±91 shallower than 30 ft. Mines go into ten slots that are reused in turn; one that goes off is removed.

### Hits

Each tick, every torpedo in flight is checked against each ship *(resolve_ship_contacts, 0x6EE0)*:

1. **Angle on the bow.** The game means to work out the target's aspect in twelve 30° sectors. The hit radius depends on the sector: **50** bow-on or stern-on, 100, 150, and **200** for a beam shot (in the ÷ 10 map units). **But it reads the wrong ship:** it takes the course of the ship whose slot number equals the *tube* number, not the ship being checked, and compares it with the sub's heading and periscope look direction, the same formula `collect_visible_ships` uses to pick a ship's silhouette *(0x6EDE)*. Tubes 9 and 10 even read past the end of the 9-slot ship table. So in practice the radius is unrelated to your aim, and a beam shot is no easier than a bow shot.
2. **Hit.** If the torpedo is within that radius, it is spent and the ship loses

   > (51 − distance, with the distance capped at 50) + (9 − level) × (7 − hull hardness)

   hit points. Hull hardness (`g_ship_settings.hull_hardness`) is 2 for every class except tankers (0), and is not in any dialog. The tankers' 0 is in the ST's saves only; the Macintosh version's saves give them 2.
3. **Sunk.** At 0 hit points or less the ship sinks (`HIT_SUNK`). With the defaults, a close hit at level 0 does 51 + 45 = 96, enough for any ship. At level 9 the second term is 0, so a hit does at most 51, which beats any ship's hit points only from very close.

**Measured in Hatari** (`tools/hatari_play.py levels`): torpedoes fired from tube 1 with the game's own key at a PT boat or a destroyer 800 ahead and coming head-on (given 127 hit points so that every hit could be read off) did 46–95 at level 0, 22–69 at level 5 and 10–51 at level 9 over five runs. The spread is the 51 − distance term: the torpedo moves in steps, so where it is when the hit registers depends on timing; restored from the same saved state, a shot does the same damage every time. Only at level 0 does every hit sink every class (at least 46 against at most 45 hit points). From level 1 a hit can leave a destroyer afloat, and at level 9 most hits did 10–30, so a PT boat (37) or a destroyer (45) usually needs two. A stern chase is slow: a torpedo made about 8.5 map units a frame against a cruising destroyer's 4.4, so it closed on a destroyer steaming away from it at only about 4 a frame.

Torpedoes move in `sub_update`, which `game_tick` calls once per ship slot, while each ship is checked for hits only once a pass. So with nine slots a torpedo moves nine steps between two checks of the same ship, which looks as if it could carry it past a small target. **Not seen in Hatari:** head-on at level 9 with nine slots, 6 of 6 shots still hit (with the bow-on hit radius of 50).

### Damage to the sub

All damage goes through one routine *(damage_subsystem, 0x5946)*. It marks one of **14 systems** (`DamageSystem`, number taken mod 14) as damaged, and a system can only be damaged once. Hull damage goes up by the system's number + 1, and **above 50 the sub is lost**. The systems match the compartments on the control-room screen:

| # | System | # | System |
|---:|---|---:|---|
| 0 | Periscope (lowered, view lost) | 7 | Forward torpedo room (bow doors closed, can't reopen) |
| 1 | Control room | 8 | Radio (Special › Radio for help greyed out) |
| 2 | Radar | 9 | Fuel tank (leaks) |
| 3 | Speed gauge | 10 | Battery (electric power stops, no charging) |
| 4 | Depth gauge | 11 | Engine room (diesels stop, can't restart) |
| 5 | Heading gauge | 12 | Rudder (stuck where it is) |
| 6 | Aft torpedo room (stern doors closed, can't reopen) | 13 | Dive planes (stuck where they are) |

Because hull damage grows by the system number + 1, losing the dive planes (14 points) hurts far more than losing the periscope (1). Losing all 14 systems adds 105 points, so the 50-point limit is reached long before that. Damaged systems stay damaged until the next [resupply](#resupply). The damage comes from:

| Cause | Condition | Effect |
|---|---|---|
| **Collision** | A ship within 100 (÷ 10 units) while the sub is shallower than 2,500 | "You collided with a ship!", the sub is lost *(resolve_ship_contacts, 0x6E06)* |
| **Ship passing overhead** | Same distance, depth 2,500–4,000 | Radar damaged, and the periscope too if it is raised *(0x6E2A)* |
| **Gunfire** | Level above 0; an aggressive ship within 500 + 250 × level (measured in Hatari: first attack attempts at 725, 1,735 and 2,748 at levels 1, 5 and 9) of the last known position but more than 100 from it, sub shallower than 3,000 and within 500 + 250 × level of the ship; 1 chance in 3 per attack | A random one of systems 0–11 *(ship_move, 0x63E2)* |
| **Depth charges** | An aggressive ship within 100 of the last known position, sub deeper than 25 ft. Attacks (gunfire or charges) share one cooldown of 60 time units | The charge goes off at the **last known depth**. The miss is the 3-D distance from the ship to the sub (with the depth error ÷ 10 as the third axis), ÷ 10. Under 300: an explosion sound only. Under 14: the screen flashes and a random one of the 14 systems is damaged (XBIOS `Random`) *(ship_move)* |
| **Pressure** | Deeper than 30,000, a strain counter grows each tick until it reaches Hull Strength × 180 | A creaking sound and a random one of the 14 systems; the counter starts again *(sub_depth, 0x41EA)* |
| **Mines** | Running into a live mine shallower than 30 ft | "Your sub was destroyed by a mine" *(sub_update, 0x3744)* |

A hunting ship aims at where the sub was last seen, not where it is, and sets its charges to the depth the sub was last seen at. So after being spotted, **change depth** as well as moving away. A charge only damages within 140 (÷ 10 units) in three dimensions, so being 14 ft (1,400) off the last known depth is already enough to avoid damage, **as long as the ship doesn't hear the sub again** on its way in: every time it does, the last known position and depth are set to where the sub is now. Go deep and quiet enough not to be heard (the table in [How ships spot the sub](#how-ships-spot-the-sub)).

**Seen in Hatari** (`tools/hatari_play.py attack`):
- **Gunfire.** At level 5 a destroyer 1,200 east of a stopped, surfaced sub spotted it at 1,187 and closed in. On the way, to 226, it hit three to five times in three runs, each hit marking a random system (the speed gauge, periscope, control room, aft torpedo room, fuel tank). A hit on a system already damaged changed nothing.
- **Depth charges.** With the sub stopped at 45 ft, power off, and its last known position set to that spot, a destroyer passing over dropped two charges (misses 2 and 7), each damaging a system. At level 5 it did the same with the sub 13 or 15 ft below the last known depth: the destroyer heard the sub as it came in and the last known depth followed it to 58 and 60 ft. At level 0, where a silent sub at that depth can't be heard, the last known depth stayed at 45 ft: 15 ft below it the charges missed by 15 and did nothing; 13 ft below, they missed by 14 (nothing) and 13 (a system damaged), as the 14 limit says.

### Resupply

Coming within 1,000 (map units ÷ 10) of the **sub tender**, shallower than 2,000 (20 ft), starts a resupply once per visit (`g_status.tender_visit`; it resets once you are 1,000 or more away) *(resolve_ship_contacts, 0x6D94 → tender_resupply, 0x113EA)*. The code also means to require that the sub's heading be within 50° of the tender's course, but both headings are in hundredths of a degree and it takes their difference mod 360 with a signed remainder. The check therefore passes for any heading **except** one between 0.01° and 3.09° off the tender's course: in practice there is no heading condition, apart from a small blind spot when you run almost parallel to the tender.

- fuel is pumped back up to 400,000 and the battery to 1,000,000, 10,000 at a time with a sound per step
- all 14 damaged systems are repaired and hull damage goes back to 0
- the torpedo/mine loadout dialog appears again *(loadout_dialog, 0xA366)*: 24:0, 23:2, 22:4, 21:6, 20:8 or 19:10. The mine count is set at once; torpedoes are then loaded one at a time up to the new count
- Special › Radio for help is enabled again

**Seen in Hatari** (`tools/hatari_play.py resupply` and `radio`):
- With fuel at 100,000, the battery at 300,000, the radar and fuel tank damaged and 5 torpedoes, the sub was placed 900 east of the tender, surfaced, heading 90° off its course. Within 630 frames the fuel and battery were full and the damage cleared; the loadout dialog came up ([screenshots/resupply-loadout.png](screenshots/resupply-loadout.png)) and after 19:10 the torpedoes were loaded up to 19. Mines already in the tubes are kept as well ([BUGS.md](BUGS.md#the-loadout-dialog-forgets-the-mines-already-in-the-tubes)).
- Special › Radio for help with the tender 78,000 map units away set the tender's waypoint 0 to exactly 1,800 west and 1,800 north of the sub and its next waypoint to 0. It then sailed 27.0 map units a frame along its path against 13.4 on its route (Rapid Sub on both times), exactly double, resupplied the sub on arrival, and went on to waypoint 1 of its route.

## Timing

The game's clock is the VBL counter `_vbclock`: 60 frames a second on a US ST or in Hatari with TOS 1.04 US (50 on a European colour ST). There are two step sizes, both capped at 20 frames and multiplied by 10 under Special › Rapid Sub:

- `g_dt` is the sub's: the frames since `sub_update` last ran. `game_tick` calls `sub_update` once per ship slot, so it runs several times a pass.
- `g_ship_dt` is the ships', the attack and alarm timers' and the mine fuses': the frames since the last pass of the main loop *(mission_tick)*.

On an 8 MHz ST the main loop is slow, so both lose time, the ships far more ([BUGS.md](BUGS.md#the-game-loses-time-and-the-ships-lose-most-of-it)). Measured in Hatari on the main screen, 60 Hz:

| | Measured | Nominal |
|---|---|---|
| One pass of the main loop | 61–75 frames (no live enemy ships), 135–169 frames (eight), over two runs | |
| Ship time per pass | 20 frames (always capped) | the whole pass |
| Delay loop of 400,000 counts | 210 frames (3.5 s) | |

And for the sub, with no live enemy ships (more ships make it a little slower):

| Running | Per frame | So |
|---|---|---|
| Diesels, flank, surfaced | 3.9 map units, fuel −1.4, battery +35 | a quadrant (50,000) in 3.6 min; a full tank (400,000) lasts 78 min; an empty battery is full in 8 min |
| Diesels, flank, Rapid Sub | 38 map units | a quadrant in 22 s |
| Electric, flank, at 50 ft | 2.5 map units, battery −21 | a full battery (1,000,000) lasts 13 min |
| Electric, stopped, at 50 ft | battery −4 | a full battery lasts 69 min |
| Any drive, below 21 ft | oxygen −1.6 | a full tank (about 100,000) lasts 17 min, under 2 min with Rapid Sub |

The nominal figure for the diesels at flank is 6.93 map units a frame (1,980 × 35 ÷ 10,000); the shortfall is time lost to the cap and to rounding each small step down. Rapid Sub multiplies everything by about ten, including fuel, battery and oxygen use, while the mission clock still runs in real frames.

**At 50 Hz** (Hatari with TOS 2.06 UK, the only European TOS of 1.04 or later at hand; same 8 MHz ST) almost nothing changes in real time, because the game is limited by the CPU, not the frame rate:

| | 60 Hz | 50 Hz |
|---|---|---|
| One pass, no live enemy ships / eight | 1.0–1.25 s / 2.25–2.8 s | 1.25 s / 2.8 s (63 / 141 frames) |
| Delay loop of 400,000 counts | 3.5 s | 3.5 s (173 frames) |
| Diesels, flank: map units a second | 233 (a quadrant in 3.6 min) | 219 (3.8 min) |
| Electric, flank: map units, battery a second | 152, −1,240 (battery lasts 13 min) | 145, −1,175 (14 min) |
| Oxygen a second, submerged | −97 (17 min) | −93 (18 min) |
| One unit of a mission's time limit (3,600 frames) | 60 s | 72 s |

The enemy ships get 20 frames per pass at either rate, so they move about as fast in real time; the sub, which counts every frame up to the cap, is about 6% slower at 50 Hz; and the time limits last 20% longer. On balance a European ST is slightly easier.

## Other rules found along the way

- **Time:** each tick the game advances by the frames since the last tick (at most 20), times 10 with Special › Rapid Sub *(g_dt, g_ship_dt)*. See [Timing](#timing) for what that means in real time.
- **Spotted means no Rapid Sub:** when a ship spots the sub, Rapid Sub is unticked and greyed out, and the time scale drops back to 1. One Settings item and two Mission items are greyed out too. They come back once the detection level falls below 14,400, when every enemy ship is sunk, or when the mission is complete *(ship_detect_sub, game_tick, ship_hit, mission_complete)*.
- **Mines sink enemy ships:** every tick, each ship is checked against the live mines (±91 units ÷ 10). A ship that runs onto one sinks at once and counts like a torpedo kill *(resolve_ship_contacts)*.
- **Radio for help:** Special › Radio for help sends a MAYDAY and sends the sub tender, at double speed, to a point 1,800 map units north-west of where the sub is; it then resumes its route *(radio_for_help, ship_move)*. The MAYDAY goes out as a radio message, in Morse with sound on, and the game stands still until it ends: in Hatari about 12,500 frames (3½ minutes at 60 Hz) when no key cut it short. Any key cuts it short. Once the tender has been sunk, or the radio is damaged, the item is greyed out.
- **Running aground:** see [The submarine](#the-submarine). The manual says the tide frees the sub after a while. On the ST nothing frees it: it simply crawls off at a quarter of its speed *(sub_speed)*. Seen in Hatari: put on a shoal at flank, the sub kept moving, its speed falling from 1,980 towards 495, and crossed three chart pixels of shoal in 600 frames with `g_status.aground` set the whole time.

- **Sinking your own sub tender** gives "That was a good shot" and then "Too bad it was your subtender!" *(ship_hit, 0xCEA8)*. In every mission, an enemy that gets within 200 of the tender sinks it with a MAYDAY *(ship_detect_sub, 0x5554)*.
- **The date:** the ST has no clock, so the game asks for the month and day at the start *(ask_date)*. Those dates go into the Captain's Log ("Date Sunk").
- **Busy-wait loops:** some routines count to 6,000, 12,000, 16,000 or 400,000 in a loop as a delay, for example after saving a game. The pause is shorter on a faster machine than the original 8 MHz ST.
