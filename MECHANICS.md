# How Gato plays: mechanics from the code

This describes the rules that `GATO.PRG` (Atari ST, 1986) enforces. It is based on the routines named below, the data layouts in [FORMATS.md](FORMATS.md), and the shipped missions and save games. Addresses are offsets in the program's text segment.

## The map

- The theatre is a **5 × 4 grid of 20 quadrants**, each 50,000 map units square: 250,000 × 200,000 overall.
- Quadrants are numbered left to right from the top, with Y increasing upward:

  > quadrant = (3 − ⌊Y ÷ 50,000⌋) × 5 + ⌊X ÷ 50,000⌋ + 1  *(0x86D0)*

- **Allied waters are quadrants 1, 2, 6 and 7**, the top-left corner. After a rescue you have to bring the sub back there to finish the mission *(0x87E4)*.
- The sub always starts at (91,500, 114,000), in **quadrant 7**.
- The on-screen map divides X by 727 (then adds 22) and Y by 1,590, so a medium-resolution pixel is much wider in map units than it is tall.

To see where every mission's enemies start and go, run `python3 tools/gato_maps.py extracted/GATO decoded/maps`. The starting quadrants agree with the orders: mission 6's convoy leaves quadrant 5, mission 7's troop carriers quadrant 11, and mission 14's supply ships quadrant 10.

## Missions and how they are won

Each mission header ([FORMATS.md](FORMATS.md#mission-header-264-bytes)) sets a **category**, a **number required**, a **target quadrant** and a **time byte**. The game checks success every tick.

| Category | Success condition | Message |
|---|---|---|
| **Destroy** (1) | Ships sunk equals the number required, **or** every enemy ship is sunk | "Required number of ships have been sunk." *(0xCEF0)* |
| **Mine** (3) | Mines laid equals the number required: 8 in all three mining missions | "Mines laid successfully" then "Return to allied area." *(0x4470)* |
| **Rescue** (2) | The sub is in the **target quadrant**, shallower than depth 1,500, and the map hit-test at the sub's screen position succeeds (most likely "next to the island") | "Rescue successful." *(0x8742)* |

After any success, Destroy included, the game says "Return to allied area" and sets a flag (0x1BAF4). The mission is complete once the sub is back in quadrants 1, 2, 6 or 7, still within the time limit if there is one. Only mines in the **target quadrant** count toward a Mine mission, and a mine counts only once it has armed (see [Mines](#mines)).

**Which mission you get.** Mission › New Mission picks one at random from the frame counter: from missions 1–15 below level 6, and from all 20 at level 6 and above. So missions 16–20 only come up on the harder levels. Mission › Extra Missions first asks for the additional missions disk (it looks for a file `SEANH`), then picks from all 20 *(do_menu_command, extra_missions_dialog)*.

### The clock

- The mission clock counts **game seconds**.
- The time byte is a limit in hours **only when it is 15 or more** (30, 45, 60 or 75). The clock then runs until it passes hours × 3,600, and "Your mission time has expired." appears *(0x864E)*.
- When the byte is **1–3, the mission has no time limit**: the clock doesn't advance and the success checks skip the deadline. That applies to missions 4–7, 14, 17, 19 and 20, which are mostly convoy and escort jobs.
- Every success check also requires the clock to be under the limit (when there is one). A rescue completed after the deadline doesn't count.

## Enemy ships

Every mission has 5–8 enemy ships. Each follows a fixed route of 10–13 waypoints from the mission file.

| Class | Name pool (SHIPLIST) | Start speed | Armed | Hit points (+31) |
|---|---|---:|:---:|---:|
| PT Boat | 45–64 (`T14 #538` …) | 30 | yes | 37 |
| Destroyer | 65–88 (`Akigumo` …) | 35 | yes | 45 |
| Freighter | 0–24 | 20 | no | 43 |
| Troop Carrier | 35–44 | 20 | no | 41 |
| Tanker | 25–34 | 20 | no | 39 |

- **The "Armed" column** is a flag `ship_init` sets, but nothing in the game reads it. Whether a ship attacks depends only on the Aggressive setting for its class (see below).
- **Names:** a ship takes the first name in its class's pool that hasn't been used yet. Names stay used across missions through the 89-entry "name used" table in the save file, so the same hulls aren't sunk twice. When a pool runs out it wraps round to the start of the list *(0x126D4)*.
- **Too many ships:** if more than 79 of the 89 names are taken, a new mission isn't started and "You sunk the entire enemy fleet" appears instead *(0x11FCE)*.
- **Movement:** each tick the movement routine *(0x603E)* steers every ship toward its next waypoint, working in map units ÷ 10 *(0x6A4C)*. When the map hit-test finds an island ahead, the ship steers around it *(0xA5B8)*.
- **Speed:** while the sub is undetected every ship moves at the **Cruise Speed** from the Ship Settings dialog (8, 10 or 24) plus the level. Once the sub is detected, each class switches to its own **Battle Speed** (8, 15 or 30) plus the level *(0x11C5C)*.
- **Detected sub:** once the sub is detected, ships whose class is ticked **Aggressive** in Ship Settings head for its **last known position** and attack (see [Combat](#combat)). By default those are the PT boats and destroyers. A ship that isn't aggressive and is within 5,000 of the sub steers by the sub's position instead, most likely away from it *(0x62A6)*.
- **Sub tender:** ship slot 0 is always your sub tender (class 5). The game sets it up itself; it isn't in `M`. An enemy within 2,000 of the tender alerts the fleet; within 200 it sinks the tender, with "MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK" *(0x548A)*. See [Resupply](#resupply).
- **Map display:** enemy ships are only drawn on the map below level 6, and in the other view below level 3; the tender is always drawn *(end of 0x603E)*. The MS-DOS manual gives the same limits: the quadrant chart at level 5 or lower, the patrol area chart below level 3.

### Ship Settings

The Ship Settings dialog has a second bug, worse than the Turn Rate one. **The Tanker row's Battle Speed buttons write the PT Boat byte** *(handler 0xA1A6)*:

- choosing a tanker battle speed changes the PT boats' battle speed instead
- the tanker byte is never set, so it stays at its saved value of 0, and **tankers stop moving once the sub is detected**. That last part is an inference from the speed formula; I haven't watched it in the game.

## The submarine

| Resource | Full | Warning | Out |
|---|---:|---|---|
| Battery | 1,000,000 | "Battery low" at 50,000 or below | "Battery dead" at 0 |
| Fuel (diesel) | 400,000 | "Fuel low" at 50,000 or below | "Fuel empty" at 0 |
| Oxygen | about 100,000 | "O2 low" at 10,000 or below | "You expired due to the lack of oxygen" |

- **Propulsion** is electric (0), off (1) or diesel (2) *(state 0x4A6)*. Diesels need the sub shallower than Diesel Depth × 1,000 + 100, some fuel and an intact engine room. Diving below Diesel Depth × 1,000 cuts the power *(0x4030)*, as the manual warns. An empty battery or fuel tank, or damage to the battery or engine room, does the same. The saves start with the power off.
- **Depth** is stored in hundredths of a foot. That makes the numbers line up with the manual and the real boat: oxygen is used below 21 ft (2,100), the diesels need 20 ft or less (Diesel Depth 2 × 1,000), the radar works above 46 ft, and "extreme pressure" starts at 300 ft (30,000), the Gato class's test depth.
- **Periscope:** it works only at depth 5,100 or less and while the periscope isn't damaged. Raised between 2,000 and 5,000, it makes the sub easier to spot *(state 0x40E, 0x579C)*.
- **Depth** 0 means surfaced. From 30,000 (300 ft) the Executive Officer warns of "Extreme pressure on hull". Rescues need a depth under 1,500.
- **Detection** is a single level. Above 9,000 the report is "We've been detected"; above 0 it is "We might have lost them". The main loop subtracts from it every tick *(0x8644)*, so it decays. Whenever a ship spots the sub, it jumps back to 18,000 and the sub's position and depth become the **last known position**. See [How ships spot the sub](#how-ships-spot-the-sub).
- **Damage** has a hull level (1–19 is "lightly damaged", with higher bands for moderate, heavy and extreme) and 14 system flags, including fuel leaking, battery, rudder and dive planes; see [Damage to the sub](#damage-to-the-sub). With the fuel-leak flag set, an extra drain scaled by the Fuel setting is applied *(0x3DCA)*.
- **Settings:** the Submarine Settings dialog stores each choice as 1, 2 or 3, and the game uses that number as a multiplier:
  - Diesel Depth × 1,000
  - Hull Strength × 180
  - Battery, Fuel and Oxygen scale their consumption accumulators
  - Turn Rate, Dive Rate and Acceleration scale the handling
  - a twelfth byte, torpedo speed, is not in the dialog and stays at 2

  **There's a bug in the dialog:** for Turn Rate, "Medium" stores 3 and "Fast" stores 2. Choosing "Fast" therefore gives you medium turning, and "Medium" gives you the fastest *(jump table at 0x9D8E)*.

## Combat

### How ships spot the sub

Every ship checks every tick *(ship_detect_sub, 0x548A)*. Distances are in map units ÷ 10, and depth in hundredths of a foot.

**By sound.** Only a ship within 4,500 of the sub counts, measured in three dimensions (horizontal distance and depth ÷ 10). It works out

> noise = |throttle| × engine × 62 + random(0–100) + level × 20

where engine is 0 with the power off, 1 on electric and 2 on diesels. The sub is heard when noise × 4,500 ÷ distance reaches **780**. So a stopped sub, or one with the power off, is quiet apart from the random term and the level. Diesels are twice as loud as electric, and noise falls off with distance.

**By sight**, checked only if the sub wasn't heard. Only a ship within 2,500 horizontally, with the sub shallower than 45 ft, counts:
- At periscope depth (20–50 ft) with the periscope up, visibility is 200.
- At 20 ft or less, visibility is 200 + (2,000 − depth) ÷ 7: about 485 on the surface.
- Otherwise it is 0.

The score is (visibility + speed ÷ 28 + random(0–150) + level × 20) × 2,500 ÷ distance, **halved at night** (Settings › Night time). The sub is seen at **900**.

Either way, detection jumps to 18,000 and the position and depth are recorded. Being heard also sounds the alarm, at most once every 240 ticks. Both checks use XBIOS `Random`; the rest of the game's chance comes from the frame counter.

**In practice:**
- Keep the throttle low, or run on electric rather than diesels, near enemy ships.
- Don't loiter at periscope depth with the periscope up, or on the surface, within 2,500 of a ship.
- Night roughly halves how far away you can be seen.
- Every level adds 20 to both scores, so at level 9 a ship can sometimes hear even a stopped sub nearby.

### Torpedoes

- The sub has **10 tubes**: 1–6 in the bow, 7–10 in the stern. A torpedo leaves on the sub's heading, or the reverse for a stern tube, at **1,350 × the torpedo speed setting**. No dialog sets that setting, so it is always 2 *(launch 0x465A)*.
- A tube fires only if its end of the boat (bow or stern) is enabled and it has nothing in flight. A tube loaded with a mine lays the mine instead *(0xF416 → 0x7EAE)*.
- Every launch takes one from the torpedo count. The loadout trades torpedoes for mines, two mines per torpedo: 24:0 up to 19:10. All the saves hold 19 torpedoes and 10 mines.
- Tubes fire only above depth 6,000.
- Mines go into ten slots that are reused in turn. Each mine records its position and a 7,200-tick timer *(0x7EAE)*.

### Mines

A laid mine records the sub's position and a 7,200-tick fuse *(lay_mine)*. It is harmless until the fuse runs out; then it is live for ships and for the sub alike *(mines_update, ship_contacts, sub_update)*. A live mine sinks any ship within 91 (map units ÷ 10), and the ship counts as a kill. It destroys the sub if the sub passes within 91 shallower than 30 ft. Each mine takes one of ten slots, which are reused in turn.

### Hits

Each tick, every torpedo in flight is checked against each ship *(0x6EE0)*:

1. **Angle on the bow.** The game means to work out the angle between the target's course and the line of fire, in twelve 30° sectors. The hit radius depends on the sector: about **50** bow-on or stern-on, rising to **200** for a beam shot (in the ÷ 10 map units). **But it reads the wrong ship:** it takes the course of the ship whose slot number equals the *tube* number, not the ship being checked *(ship_contacts, 0x6EDE)*. Tubes 9 and 10 even read past the end of the ship table. So in practice the radius is unrelated to your aim, and a beam shot is no easier than a bow shot.
2. **Hit.** If the torpedo is within that radius, it is spent and the ship loses

   > (51 − distance, with the distance capped at 50) + (9 − level) × (7 − hull hardness)

   hit points. Hull hardness is 2 for every class except tankers (0), and is not in any dialog.
3. **Sunk.** At 0 hit points or less the ship sinks. With the defaults, a close hit at level 0 does 51 + 45 = 96, enough for any ship. At level 9 the second term is 0, so a hit does at most 51, still more than any ship's hit points.

### Damage to the sub

All damage goes through one routine *(0x5946)*. It marks one of **14 systems** as damaged, and a system can only be damaged once. Hull damage goes up by the system's number + 1, and **above 50 the sub is lost**. The systems match the compartments on the control-room screen:

| # | System | # | System |
|---:|---|---:|---|
| 0 | Periscope (lowered, view lost) | 7 | Forward torpedo room (bow tubes closed for good) |
| 1 | Control room | 8 | Radio (Special › Radio for help greyed out) |
| 2 | Radar | 9 | Fuel tank (leaks) |
| 3 | Speed gauge | 10 | Battery |
| 4 | Depth gauge | 11 | Engine room (diesels stop, can't restart) |
| 5 | Heading gauge | 12 | Rudder |
| 6 | Aft torpedo room (stern tubes closed for good) | 13 | Dive planes |

Because hull damage grows by the system number + 1, losing the dive planes (14 points) hurts far more than losing the periscope (1). Losing all 14 systems adds 105 points, so the 50-point limit is reached long before that. The damage comes from:

| Cause | Condition | Effect |
|---|---|---|
| **Collision** | A ship within 100 (÷ 10 units) while the sub is shallower than 2,500 | "You collided with a ship!", the sub is lost *(0x6E06)* |
| **Ship passing overhead** | Same distance, depth 2,500–4,000 | Radar damaged, and the periscope too if it is raised *(0x6E2A)* |
| **Gunfire** | Level above 0; an aggressive ship more than 100 from the last known position, sub shallower than 3,000 and within 500 + 250 × level of the ship; 1 chance in 3 per attack | A random one of systems 0–11 *(0x63E2)* |
| **Depth charges** | An aggressive ship within 100 of the last known position (and within 500 + 250 × level of it, at most once every 60 ticks), sub deeper than 25 ft | The charge goes off at the **last known depth**. The miss is the distance from the ship to the sub, counting the depth error ÷ 10. Under 300: an explosion sound only. Under 14: the screen flashes and a random one of the 14 systems is damaged (XBIOS `Random`, mod 14) *(ship_move)* |
| **Pressure** | Deeper than 30,000, a strain counter grows each tick until it reaches Hull Strength × 180 | "Extreme pressure on hull" and a random system *(0x41EA)* |
| **Mines** | Running into a mine | "Your sub was destroyed by a mine" *(0x3744)* |

A hunting ship aims at where the sub was last seen, not where it is, and sets its charges to the depth the sub was last seen at. So after being spotted, **change depth** as well as moving away; a big depth change alone makes most charges miss.

### Resupply

Coming within 1,000 of the **sub tender**, with its bearing within 50° and the sub shallower than 2,000, starts a resupply once per visit *(0x6D94 → 0x113EA)*:

- fuel is pumped back up to 400,000 and the battery to 1,000,000, 10,000 at a time with a sound per step
- all 14 damaged systems are repaired and hull damage goes back to 0
- the torpedo/mine loadout dialog appears again *(0xA366)*: 24:0, 23:2, 22:4, 21:6, 20:8 or 19:10. Torpedoes are then loaded one at a time up to the new count

## Other rules found along the way

- **Time:** each tick the game advances by the frames since the last tick (at most 20), times 10 with Special › Rapid Sub *(g_dt, g_ship_dt)*.
- **Spotted means no Rapid Sub:** when a ship spots the sub, Rapid Sub is unticked and greyed out, and the time scale drops back to 1. One Settings item and two Mission items are greyed out too. They come back once the detection level falls below 14,400 *(ship_detect_sub, game_tick)*.
- **Mines sink enemy ships:** every tick, each ship is checked against the laid mines (±91 units ÷ 10). A ship that runs onto one sinks at once and counts like a torpedo kill *(ship_contacts)*.
- **Radio for help:** Special › Radio for help sends a MAYDAY and moves the sub tender to just short of the sub *(radio_for_help)*. Once the tender has been sunk, the item is greyed out.
- **Running aground:** near an island the sub can run onto a shoal *(g_aground)*. While aground it can't dive; the manual says the tide frees it after a while.

- **Hitting your own sub tender** gives "That was a good shot" and then "Too bad it was your subtender!" *(0xCEA8)*. Missions with a sub tender to protect also show a MAYDAY when it is attacked *(0x5554)*.
- **The date:** the ST has no clock, so the game asks for the month and day at the start. Those dates go into the Captain's Log ("Date Sunk").
- **Busy-wait loops:** some routines count to 6,000, 10,000 or 400,000 in a loop as a delay, for example after saving a game. The pause is longer on a faster machine than the original 8 MHz ST.
