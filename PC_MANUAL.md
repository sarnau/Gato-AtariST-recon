# The PC manual and the ST game

The only manual in this folder, [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf), is for the IBM PC version. This file compares what it says with what the Atari ST program (`GATO.PRG`) does, so that someone playing the ST game with the PC manual knows which parts to ignore. The ST side comes from the other documents in this folder, which were written from the decompiled code; where a point needed the code itself, the function and its text offset are given. Page numbers are the manual's printed ones (the command list is page 3, the RSD page 19, the addendum the last two leaves). The PC manual is paraphrased, not quoted. Each point is marked **Same**, **Different**, **PC only** (the ST has nothing like it) or **ST only** (the manual doesn't mention it). "Not checked" means the ST behaviour hasn't been established.

The short version: the keys are all different, the ST has a mouse-driven menu bar instead of separate chart and radar screens, the sub has 10 tubes and can lay mines, and several of the manual's tactical numbers (torpedo speed, gun range, resupply course) don't hold on the ST.

## Controls and keys

None of the PC keys do the same thing on the ST except `D`. Function keys, the numeric keypad and Tab do nothing at all ([CONTROLS.md](CONTROLS.md#keys): "All other keys are ignored").

| PC key (page 3) | PC meaning | ST key for that | What the PC key does on the ST | Status |
|---|---|---|---|---|
| F1, F3, F5, F7 | Ahead flank, full, ⅔, ⅓ | `Y`, `T`, `R`, `E` (throttle 4–1) | nothing | Different |
| F9 | All stop | `W` | nothing | Different |
| F10 | Reverse | `Q` | nothing | Different |
| F2 / F4 | Periscope up / down | Shift+`K` toggles | nothing | Different |
| F6 | Radar screen | none: the radar scope is always on the main screen; Reports › Radar (Ctrl+R) gives a report | nothing | Different |
| F8 | Fire torpedo | `1`–`0`, one key per tube | nothing | Different |
| Keypad arrows | Surface, dive, rudder left, right | `I`, `,`, `J`, `L` | nothing | Different |
| Keypad 5 | Centre rudder and planes | `K` | nothing | Different |
| `D` | Diesels | `D` | the same | Same |
| `E` | Electric | `B` | throttle 1 | Different |
| `F`, `P`, `S`, `A` | Look forward, port, starboard, aft | Shift+`I`, Shift+`J`, Shift+`L`, `<` | `F`, `A`: nothing. `P`: periscope screen. `S`: plots the sub tender on the chart | Different |
| `T` | Open/close torpedo doors | Esc (bow), `-` (stern) | throttle 3 | Different |
| `R` | Damage report (also clears the radar screen) | Reports › Exec (Ctrl+E), or a click on the damage panel | throttle 2 | Different |
| `L` | Captain's Log | Reports › Captain's Log (no key) | lower case: rudder right; upper case: look to starboard | Different |
| `C` | Patrol area chart | `M`, or a click on the quadrant chart | bridge view | Different |
| `Q` | Quadrant chart | none: the quadrant chart is always on the main screen | **reverse** | Different |
| `M` | New mission message | Mission › New Mission (Ctrl+M) | map screen | Different |
| Tab | Game control parameters | the Settings menu | nothing | Different |
| Esc | End the game and save the log | File › Game *n* › Save, then File › Quit (Ctrl+Q) | **opens or closes the bow doors** | Different |

Notes:

- **Caps Lock.** The PC manual says to play with Caps Lock on (page 5). On the ST that is a trap: with Caps Lock on, `i`, `j`, `k` and `l` type upper case and work the periscope instead of the rudder and dive planes. Play with Caps Lock off ([CONTROLS.md](CONTROLS.md#keys)).
- **Key repeat.** The manual says one press is enough and repeated presses slow the game. On the ST a key "clicks" a panel button, so one press is also enough; whether repeats slow anything was not checked.
- **ST only:** the mouse works every panel button, and the windows are clickable ([CONTROLS.md](CONTROLS.md#mouse)); the menu bar has Ctrl shortcuts ([CONTROLS.md](CONTROLS.md#menus)); `G` and `S` plot the sub's and the tender's position ([CONTROLS.md](CONTROLS.md#screens-and-charts)).

## Menus and separate screens

The PC version switches between full screens (radar, two charts, log, damage report, parameters). The ST keeps one main screen with small windows, a map screen, and a GEM-style menu bar ([SCREEN.md](SCREEN.md#screen-layout)).

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| Radar | A separate screen (F6). While it is up you can't fire, dive or surface | A scope in the instruments window, always running above 46 ft. Nothing is blocked | Different | [SCREEN.md](SCREEN.md#instruments-port_instruments-screen-01124774) |
| Quadrant chart | A separate screen (Q) | Always shown on the main screen, top centre | Different | [SCREEN.md](SCREEN.md#quadrant-chart-port_minichart-screen-2481138574) |
| Patrol area chart | A separate screen (C) | The map screen (`M`), which keeps the instruments and control panel and adds the mine-control panel | Different | [SCREEN.md](SCREEN.md#patrol-area-chart-port_map-screen-24811639140) |
| Clearing a chart trace | Press C or Q again | No command. The patrol chart is redrawn empty each time the map screen opens, and the sub's track is drawn only while it is open; the quadrant chart is redrawn when the sub changes quadrant | Different | *sub_move_position, 0x3904*; [SCREEN.md](SCREEN.md#charts) |
| Damage report | A screen with the sub diagram and a checklist (R) | The damage panel is always on the main screen. Reports › Exec gives a text report | Different | [SCREEN.md](SCREEN.md#damage-panel-port_damage-screen-3861163974) |
| The program pauses during reports | Damage report, log, parameters | The simulation stops while a report or page is up, but the **mission clock does not**: it adds all the frames that passed when the game resumes. Detection decays by the same amount. Only Game › Suspend stops the clock | Different | *mission_tick, 0x85BE* |
| ST only menus | — | TargetBook, Growler's Flag, TimeLeft, History, Rapid Sub, Radio for help, Submarine and Ship Settings, Extra Missions, Suspend | ST only | [CONTROLS.md](CONTROLS.md#menus) |

## Screen and instruments

| Instrument | PC manual (pages 5–6) | ST | Status | Source |
|---|---|---|---|---|
| Depth | Gauge stops at 399 ft | The dial turns once per 400 ft. The game sets no maximum depth; below 300 ft the hull takes pressure damage | Different | [SCREEN.md](SCREEN.md#elements), *sub_depth, 0x3F80* |
| Speed | 0–20 knots | Readout up to 19 (speed ÷ 100; full throttle on diesels is 1,980). Electric drive halves the speed | Same | [SCREEN.md](SCREEN.md#elements) |
| Heading | Compass degrees, 0 = north | The same | Same | [MECHANICS.md](MECHANICS.md#the-map) |
| Fuel light | Red when critically low | Lit below 50,000 of 400,000 (12.5%) | Same | [SCREEN.md](SCREEN.md#elements) |
| Battery light | Blinks when dangerously low | Lit below 50,000 of 1,000,000 (5%) | Same | [SCREEN.md](SCREEN.md#elements) |
| Charging light | Red while charging | The "Charge" box is inverted red | Same | [SCREEN.md](SCREEN.md#elements) |
| Oxygen | Triangle pointer | A marker beside the panel; lamp at 10% | Same | [SCREEN.md](SCREEN.md#elements) |
| Torpedoes | Count, a door light, four tube lights for tubes 1–4 | Count, two door buttons (bow and stern), ten tube buttons; a running tube is filled blue | Different | [SCREEN.md](SCREEN.md#elements) |
| Power | Electric, diesel or off | Batt / Off / Diesel lamps | Same | [SCREEN.md](SCREEN.md#elements) |
| Damage light | Red light and a beep on new damage | The "Damage" box flashes red and a lamp lights by the compartment. The beep was not checked | Same | [SCREEN.md](SCREEN.md#damage-panel-port_damage-screen-3861163974) |
| Scope arrow | Shows where the periscope looks | The look-direction compass | Same | [SCREEN.md](SCREEN.md#periscope-button-and-compass-the-colour-hit-test) |
| Crosshair | Only with the periscope up | The same; it is fixed in the view | Same | [SCREEN.md](SCREEN.md#the-view-port_view-screen-075639139) |
| Colours | Sub and tender green, enemies red on the charts | All dots are white | Different | [SCREEN.md](SCREEN.md#colours) |

## Submarine handling

| Point | PC manual (pages 6–8) | ST | Status | Source |
|---|---|---|---|---|
| Diesels underwater | Power goes off below 20 ft | Off below Diesel Depth × 10 ft; Diesel Depth is 10, 20 or 30 in Settings › Submarine | Same (adjustable) | [MECHANICS.md](MECHANICS.md#the-submarine) |
| Diesel vs electric | Diesels give more range and speed | Electric drive halves the target speed. Diesels recharge the battery | Same | [MECHANICS.md](MECHANICS.md#the-submarine) |
| Consumption | Rises steeply with speed | Rises in a straight line with the throttle: battery drain is (Battery setting + 3) × (throttle + 1) per time unit, so stopped on electric still drains and reverse drains nothing | Different | *sub_power, 0x3DC6* |
| Silent running | Only at ⅓ speed | No threshold: noise is \|throttle\| × engine × 62, so every step counts. Electric is half as loud as diesels; power off or stopped is silent apart from the random and level terms | Different | [MECHANICS.md](MECHANICS.md#how-ships-spot-the-sub) |
| Turning | Faster at higher speed | The turn rate is proportional to the speed; a stopped sub doesn't turn | Same | *sub_turn, 0x3B72* |
| Buoyancy | Stopped below 20 ft, the sub sinks slowly; the planes need way on | Depth changes only with the dive planes, at the Dive Rate, whatever the speed. A stopped sub holds its depth and can still dive or rise | Different | *sub_depth, 0x3F80* |
| Periscope depth | 20–45 ft | The view works to 51 ft. Ships can see a raised periscope only shallower than 45 ft | Same | [MECHANICS.md](MECHANICS.md#the-submarine) |
| Periscope field | 90° wide, turned in 90° steps | ±45° around ahead, starboard, astern or port | Same | [SCREEN.md](SCREEN.md#the-view-port_view-screen-075639139) |
| Bridge view | Same as the periscope on the surface | Available shallower than 15 ft, without the crosshair | Same | [CONTROLS.md](CONTROLS.md#screens-and-charts) |
| Open doors | Slow the sub a little | −10% speed, only for the doors at the end the sub is moving toward | Same | [MECHANICS.md](MECHANICS.md#the-submarine) |
| Oxygen | Used below 20 ft; refilled on the surface with the diesels running | Used below 21 ft; refilled whenever shallower, engine or not | Different | *sub_oxygen, 0x3BE2* |
| Running aground | The tide frees the sub after a while; back off | On shoal the speed is quartered and the sub can't dive; it can move off on its own power. Land destroys the sub. No tide | Different | [MECHANICS.md](MECHANICS.md#the-submarine) |
| Passing under a ship | Allow 20–25 ft for the masts plus the ship's draft | Within 100 (map units ÷ 10) of a ship: lost if shallower than 25 ft, radar (and a raised periscope) damaged between 25 and 40 ft, safe below | Same idea | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Speed settings | — | Submarine Settings: Turn Rate (Medium and Fast swapped), Dive Rate, Acceleration, Hull Strength, consumption rates | ST only | [MECHANICS.md](MECHANICS.md#the-submarine), [BUGS.md](BUGS.md#submarine-settings-turn-rate-medium-and-fast-are-swapped) |

## Missions and the map

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| Map | 20 quadrants, 1 at the bottom left | 5 × 4 quadrants, numbered from the bottom left | Same | [MECHANICS.md](MECHANICS.md#the-map) |
| Islands (page 11 figure) | Quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18, 19 | The same twelve | Same | [SCREEN.md](SCREEN.md#patrol-area-chart-port_map-screen-24811639140) |
| Allied quadrants | 1, 2, 6, 7 | The same; the mission ends when you get back there | Same | [MECHANICS.md](MECHANICS.md#missions-and-how-they-are-won) |
| Quadrants 11 and 16 | Fairly neutral, few enemies | Not checked as a rule. Several missions start or route ships there (mission 7's troop carriers leave quadrant 11; mission 10's freighters leave 16) | Not checked | [decoded/missions.csv](decoded/missions.csv) |
| Start | Title, then the first mission message, then the main screen in quadrant 7 with full supplies, stopped and surfaced | Title, a date prompt, the torpedo/mine loadout, then the main screen in quadrant 7 with full fuel and battery, power off. **No mission is given** until Mission › New Mission | Different | *main*; [CONTROLS.md](CONTROLS.md#outside-the-game-screen) |
| Mission types | Intercept a convoy or fleet, resupply or rescue friendly forces, land a spy or commandos | Destroy (sink *n* ships), Rescue, and Mine (lay 8 mines in a quadrant). No landing or resupply-delivery missions | Different | [MECHANICS.md](MECHANICS.md#missions-and-how-they-are-won) |
| Rescue | Get to the position and stop on the surface for long enough | Be in the target quadrant, shallower than 15 ft, over an island's shoal. No stop and no waiting: it succeeds on the first tick | Different | [MECHANICS.md](MECHANICS.md#missions-and-how-they-are-won), *mission_tick, 0x85BE* |
| Time limits | Some missions must be done in time | 12 of the 20 missions have a limit of 30–75 units of 3,600 frames; the other 8 have none. Reports › TimeLeft shows it | Same | [MECHANICS.md](MECHANICS.md#the-clock) |
| New mission any time | Yes | Yes, except while a ship has you spotted, and missions 16–20 only from level 6 | Same | [CONTROLS.md](CONTROLS.md#menus) |
| Message header | Classification and a date-time group (day and Zulu time) | "TO: GROWLER / FROM: COMSUBPAC" and the orders. No date-time group; a few orders start with URGENT or TOP SECRET | Different | [SCREEN.md](SCREEN.md#full-screen-pages) |
| Morse | Above level 7 the message is not printed, only sent | From level 8, New Mission sends the orders in Morse only. With sound off at those levels you get neither text nor Morse; Mission › View Current shows the text at every level (a bug) | Same, with a gap | *radio_message, 0x12188*; [BUGS.md](BUGS.md#view-currents-level-8-test-always-passes) |
| Fake messages | The enemy may break the code and send fakes, more often at higher levels | No mechanism: the orders are fixed text from the file `M` | PC only | *start_mission, 0x11FCE* |
| Mine missions, Extra Missions disk | — | Mine missions and Mission › Extra Missions (needs a disk with a file `SEANH`) | ST only | [MECHANICS.md](MECHANICS.md#missions-and-how-they-are-won) |

## Detection

| Point | PC manual (pages 14–17) | ST | Status | Source |
|---|---|---|---|---|
| What gives you away | Depth, distance, day or night, luck; time and speed with anything above water | Sound (throttle, engine, distance in 3-D including depth, level) and sight (depth, periscope, speed, distance, night, level), each with a random term | Same idea | [MECHANICS.md](MECHANICS.md#how-ships-spot-the-sub) |
| Radar | Easier to detect than the periscope | Plays no part in detection. Only a raised periscope (20–45 ft) or being at 20 ft or less can be seen | Different | [MECHANICS.md](MECHANICS.md#how-ships-spot-the-sub) |
| Best periscope depth | Ideally 40–45 ft | Anywhere from 20 to 45 ft with the periscope up gives the same visibility, 200; at 20 ft or less it is higher | Different | [MECHANICS.md](MECHANICS.md#how-ships-spot-the-sub) |
| Firing a torpedo | Once you torpedo a ship, warships will come | A hit doesn't change detection. Only the sound and sight checks do | Different | *ship_hit, resolve_ship_contacts, ship_detect_sub* |
| Run deep | Recommended | Below 45 ft you can't be seen at all; depth also counts in the sound distance (1 ft = 10 units) | Same | [STRATEGY.md](STRATEGY.md#not-being-found) |
| Radar range | About 10% more than visual | Radar 3,500 against 3,150 for the periscope (map units ÷ 10): 11% more | Same | [SCREEN.md](SCREEN.md#instruments-port_instruments-screen-01124774), [SCREEN.md](SCREEN.md#the-view-port_view-screen-075639139) |
| Radar shows islands | As circles | Only ships are shown | Different | *update_ship_radar_echo, 0x5128* |
| Who hunts you | Patrol boats and destroyers | Whichever classes are ticked Aggressive in Settings › Ships; PT boats and destroyers by default. Cancel in that dialog clears them all (a bug) | Different | [MECHANICS.md](MECHANICS.md#ship-settings) |
| Unarmed ships | — | Within 5,000 of a detected sub they turn away at their own speed | ST only | [MECHANICS.md](MECHANICS.md#enemy-ships) |

## Torpedoes and guns

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| Tubes | Four forward tubes | Ten: 1–6 in the bow, 7–10 in the stern, each fired by its own key | Different | [MECHANICS.md](MECHANICS.md#torpedoes) |
| Torpedoes carried | 24 | 24 to 19, traded for 0 to 10 mines in the loadout dialog. Every save, the start position included, holds 19 and 10 | Different | [MECHANICS.md](MECHANICS.md#torpedoes) |
| Reloading | The crew reloads each tube after a shot | No reload time as such: a tube can fire again once its last torpedo's run (2,700 time units) is over, hit or not | Different | [MECHANICS.md](MECHANICS.md#torpedoes) |
| Torpedo speed | 60 knots, three times the sub's top speed | 14 map units per time unit. The sub moves speed × 35 ÷ 10,000, so that is 40 on the sub's speed readout: twice its top speed | Different | [MECHANICS.md](MECHANICS.md#torpedoes), *sub_move_position, 0x3904* |
| Range | — | About 37,800 map units, a little more than radar range | ST only | [MECHANICS.md](MECHANICS.md#torpedoes) |
| Firing depth | — | Only shallower than 60 ft, with the doors at that end open | ST only | [CONTROLS.md](CONTROLS.md#torpedoes-and-mines) |
| Aiming | Lead moving targets; hits get less likely the farther the torpedo runs | A torpedo hits within 50–200 (map units ÷ 10) of a ship. Because of a bug the radius doesn't depend on the target's aspect, and it doesn't shrink with the run | Different | [BUGS.md](BUGS.md#torpedo-hit-radius-reads-the-wrong-ship) |
| One-hit sinkings | Usual at low levels; otherwise the ship is slowed | Any hit sinks any ship at level 0. At level 9 a hit sinks only from very close. A ship that survives keeps its speed | Different | [MECHANICS.md](MECHANICS.md#hits), *resolve_ship_contacts* |
| Spread of shots | Fire several in quick succession at several targets | Works, from different tubes | Same | [STRATEGY.md](STRATEGY.md#attacking) |
| Mines | — | One per tube, armed after 7,200 time units, sink any ship (and your sub above 30 ft) within ±91 | ST only | [MECHANICS.md](MECHANICS.md#mines) |
| Enemy weapons | Patrol boats carry guns, torpedoes and depth charges in small numbers | Guns and depth charges only, with no ammunition limit. No enemy torpedoes | Different | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Gun range | Destroyers' guns reach up to twice your torpedo range | 500 + 250 × level (map units ÷ 10): 7,500 map units at level 1 up to 27,500 at level 9, always shorter than a torpedo's run. No gunfire at level 0 | Different | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Gun hits | Usually fatal; the first salvo almost always hits | One chance in three per attack (attacks every 60 time units), and a hit damages one system, adding 1–12 hull points | Different | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Depth charges | Set to a depth; must go off close to the hull | Set to the depth where you were last seen, aimed at where you were last seen. Damage only within 140 in 3-D (map units ÷ 10, 1 ft = 10) | Same | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Enemy speed | Patrol boats and destroyers are faster than the sub | A hunting PT boat moves about 13.8 and a destroyer 15.6 map units per frame at level 0, against 6.9 for the sub at full speed on diesels | Same | [MECHANICS.md](MECHANICS.md#enemy-ships) |

## Damage and repairs

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| What can be damaged | Compartments shown on a diagram; control room and bridge are critical | 14 systems. Each adds its number + 1 to the hull damage, so the dive planes (14), rudder (13) and engine room (12) are the costly ones; the control room adds 2 | Different | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| When the sub is lost | When damage has piled up | Hull damage above 50, a collision, land, oxygen out, or one of your own live mines | Same idea | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Pressure | — | Below 300 ft a system breaks every Hull Strength × 180 time units | ST only | [MECHANICS.md](MECHANICS.md#damage-to-the-sub) |
| Repairs | Only at the sub tender | Only at the sub tender: all systems and the hull at once | Same | [MECHANICS.md](MECHANICS.md#resupply) |

## Resupply

| Point | PC manual (page 10) | ST | Status | Source |
|---|---|---|---|---|
| Where the tender is | Cruising in quadrants 1, 2, 6 and 7 | A fixed 7-point route inside those four quadrants | Same | *init_tender, 0xDB98* |
| Tender speed | Slows to about 3 knots as you approach | Keeps its normal speed; it never slows for the sub | Different | *ship_move, 0x603E* |
| How to resupply | Come close on a parallel course | Within 1,000 (map units ÷ 10), shallower than 20 ft. The heading test is broken, and **running parallel is the one case where it fails** (within about 3° of the tender's course) | Different | [BUGS.md](BUGS.md#resupply-heading-check-mixes-degrees-and-hundredths) |
| What you get | Repairs, torpedoes, fuel | Fuel, battery, all repairs, a new torpedo/mine loadout, Radio for help again | Same | [MECHANICS.md](MECHANICS.md#resupply) |
| Don't sink the tender | You'd lose resupply | The same, with a message. Enemies within 200 of the tender also sink it | Same | [MECHANICS.md](MECHANICS.md#other-rules-found-along-the-way) |
| Radio for help | — | Calls the tender at double speed to a point near you | ST only | [MECHANICS.md](MECHANICS.md#other-rules-found-along-the-way) |

## Scoring, the log and saving

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| Rating | Your efficiency is rated by COMSUBPAC | No score or rank. The record is the Captain's Log and Growler's Flag (missions completed by type) | Different | [CONTROLS.md](CONTROLS.md#menus), *show_growlers_flag, mission_complete* |
| Captain's Log | Ships sunk and total tonnage | The same, with a date per ship (wrong for January to September, a bug) | Same | [BUGS.md](BUGS.md#the-captains-log-prints-dates-from-january-to-september-wrongly) |
| Log across sessions | Kept when you start the game again, unless you were sunk | Kept only in a saved game. Starting the program, File › New Game and the restart after losing the sub all load `GAME0`, whose log is empty | Different | [FORMATS.md](FORMATS.md#game0game5-saved-games) |
| Clearing the log | A parameter (7), or automatically when the known enemy ships run out | No option. When 80 of the 89 ship names are used, New Mission refuses ("You sunk the entire enemy fleet") and the log stays as it is | Different | *start_mission, 0x11FCE* |
| Saving | Esc ends the game and saves the log | File › Game 1–5 › Save stores everything; Quit saves nothing | Different | [CONTROLS.md](CONTROLS.md#menus) |

## Time compression

| Point | PC manual | ST | Status | Source |
|---|---|---|---|---|
| Rapid Sub Deployment (page 19) | On the chart, `Z`, a password and X,Y coordinates move the sub there. Not possible while a ship has you on sonar | Not in the ST program: no such key, prompt or password | PC only | [CONTROLS.md](CONTROLS.md#keys) |
| Rapid Sub | — | Special › Rapid Sub (Ctrl+D): time × 10. It doesn't use mission time, and it is switched off while a ship has you spotted | ST only | [MECHANICS.md](MECHANICS.md#the-clock), [MECHANICS.md](MECHANICS.md#other-rules-found-along-the-way) |
| Run speed (addendum) | 0, 1.0 or 2.5 to match the CPU | None. The game runs on the 50/60 Hz frame counter, but a few delay loops are shorter on a faster ST | PC only | [BUGS.md](BUGS.md#delays-depend-on-the-cpu-speed) |

## Settings

The PC "game control parameters" (Tab, pages 10–11 and the addendum) map onto the ST Settings menu like this.

| PC parameter | ST | Status | Source |
|---|---|---|---|
| Difficulty 0–9 | Settings › Level 0–9 (Ctrl+L), greyed out while spotted | Same | [CONTROLS.md](CONTROLS.md#menus) |
| Sound 1/0 | Settings › Sound (Ctrl+S) | Same | [CONTROLS.md](CONTROLS.md#menus) |
| Time of day 1/0 | Settings › Day time / Night time. Night halves the range at which you are seen | Same | [MECHANICS.md](MECHANICS.md#how-ships-spot-the-sub) |
| Reset Captain's Log | None (see above) | PC only | — |
| Run speed, map background, PCjr colours | None | PC only | — |
| — | Settings › Submarine and Settings › Ships | ST only | [MECHANICS.md](MECHANICS.md#the-submarine), [MECHANICS.md](MECHANICS.md#ship-settings) |

What the level changes: both manuals agree that enemy ships appear on the quadrant chart only at level 5 or lower and on the patrol area chart only below level 3 ([MECHANICS.md](MECHANICS.md#enemy-ships)). On the ST the level also adds 20 per step to both detection scores, reduces torpedo damage, enables gunfire above 0, opens missions 16–20 from level 6 and hides the orders' text from level 8 ([STRATEGY.md](STRATEGY.md#before-you-start)).
