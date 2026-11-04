# Gato controls (Atari ST)

Every menu item and keyboard command in `GATO.PRG`, read from the menu setup (`init_menus`), the menu dispatcher (`handle_menu_command`), the keyboard handler (`handle_game_key`) and the Ctrl-key table (`handle_ctrl_key`). See [MECHANICS.md](MECHANICS.md) for what the controls do to the game, and [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf) for the PC version's manual, whose keys differ (key by key in [PC_MANUAL.md](PC_MANUAL.md#controls-and-keys)). For a player's introduction, see [MANUAL.md](MANUAL.md).

Most keys work by "clicking" a fixed point on the control panel, so a key does exactly what clicking that button does. That includes being ignored when the system behind it is damaged. System numbers below are the damage-table indices (`DamageSystem` in `gato.h`).

## Menus

The menus are built in code, not in `GATORSC.RSC`. Item names are as spelled in the program.

| Menu | Item | Key | Does |
|---|---|---|---|
| Desk | About Gato | | Credits ("Atari ST version by Digital Illusions") |
| File | New Game | Ctrl+N | Asks "Start a New Game?", then reloads the start position (slot 0, `GAME0`) and asks for the torpedo/mine loadout |
| File | Game 1 … Game 5 | | Asks Load or Save, for that slot (`GAME1`–`GAME5`) |
| File | Quit | Ctrl+Q | Confirm, restore the palette and exit. The menu shows no key letter, but Ctrl+Q works |
| Game | Suspend / Continue | | Pause and resume. Mouse clicks in the windows and all keys (Ctrl keys too) are ignored while suspended |
| Reports | Radar | Ctrl+R | Radar operator's report: how many ships are within 3,500 (map units ÷ 10, i.e. 35,000 map units), and the nearest one's heading, speed and range. "Radar damaged" if system 2 is hit, "Sub too deep for radar" at 46 ft or deeper |
| Reports | Exec | Ctrl+E | Executive Officer's status report: battery, fuel, oxygen, rudder and dive planes, detection, hull damage |
| Reports | TargetBook | | Identification pictures of each ship type and the subtender |
| Reports | TimeLeft | Ctrl+T | Mission time: limit, elapsed, left. Greyed out when the mission has no time limit (a limit under 15) and once the time has run out |
| Reports | Captain's Log | | Every ship sunk: name, type, tonnage and the date sunk ("MM/DD-1943", from the date typed in at the start), with the total tonnage |
| Reports | Growler's Flag | | Completed Destroy, Rescue and Mine missions |
| Settings | Level | Ctrl+L | Difficulty 0–9. Greyed out while a ship has you spotted |
| Settings | Sound | Ctrl+S | Sound on/off (ticked when on) |
| Settings | Day time / Night time | | Visual detection is halved at night; the view is drawn darker. The current one is greyed out |
| Settings | Submarine | | Submarine Settings dialog (see FORMATS.md; has the Turn Rate bug) |
| Settings | Ships | | Ship Settings dialog (has the Tanker battle-speed bug). With TOS 2.06, OK crashes the game ([BUGS.md](BUGS.md#ship-settings--ok-crashes-the-game-on-tos-206)) |
| Mission | New Mission | Ctrl+M | A random mission: 1–15 below level 6, 1–20 from level 6. The orders come as a radio message, sent in Morse when sound is on; from level 8 the text isn't printed, so there is only the Morse, and with sound off as well the page stays blank until a key is pressed (seen in Hatari). View Current still shows the text. Greyed out while a ship has you spotted; refused ("You sunk the entire enemy fleet") once 80 ship names are used |
| Mission | View Current | Ctrl+V | The current orders again, as text and without Morse, at every level (the level-8 test calls an empty stub whose leftover result keeps the text on). Greyed out until a mission has been given |
| Mission | Extra Missions... | | "Requires an additional missions disk": OK looks for a file `SEANH` and, if it is there, starts a random mission 1–20 |
| Special | Rapid Sub | Ctrl+D | Time × 10 (ticked when on). Switched off and greyed out, together with Level and New Mission, while a ship has you spotted; enabled again when the detection timer falls below 14,400 or the mission ends |
| Special | History | | The Gato-class history from the file `H` |
| Special | Radio for help | | MAYDAY; the subtender comes at double speed to a point 1,800 map units north-west of you, well inside resupply range. Greyed out once the tender is sunk or while the radio (system 8) is damaged |

Ctrl keys work only with Ctrl alone held (no Shift or Alt), and do nothing while their menu item is greyed out.

Ctrl+Alt+right Shift+N (exactly these modifiers) shows the hidden "Nancy - I Love You" message.

## Keys

Upper- and lower-case letters do the same, except `I`, `J`, `K` and `L`: lower case steers, upper case works the periscope. The game checks the character typed, so with Caps Lock on these four keys work the periscope.

### Speed and power

| Key | Does |
|---|---|
| `Y` | Throttle 4 (fastest) |
| `T` | Throttle 3 |
| `R` | Throttle 2 |
| `E` | Throttle 1 |
| `W` | Stop (throttle 0) |
| `Q` | Reverse (throttle −1) |
| `B` | Electric motors (battery). Only with charge left and an intact battery (system 10) |
| `O` | Power off |
| `D` | Diesels. Only shallower than the Diesel Depth setting (10, 20 or 30 ft) plus 1 ft, with fuel and an intact engine room (system 11) |

### Steering and diving

The keys form a cross: `I` above, `J` `K` `L` in the middle, `,` below.

| Key | Does |
|---|---|
| `J` | Rudder left |
| `L` | Rudder right |
| `I` | Dive planes up (rise) |
| `,` | Dive planes down (dive). Ignored while aground |
| `K` | Centre rudder and dive planes |

Rudder keys do nothing while the rudder (system 12) is damaged, and dive-plane keys while the planes (system 13) are damaged.

### Periscope

| Key | Does |
|---|---|
| Shift+`K` | Raise or lower the periscope. Ignored while the periscope (system 0) is damaged |
| Shift+`I` | Look ahead |
| Shift+`L` | Look to starboard |
| `<` | Look astern |
| Shift+`J` | Look to port |

Shift+`K` clicks (600,15), inside the periscope button (587,3)–(608,29), which `handle_periscope_control_click` handles by toggling `Periscope.up`. These are separate from the lower-case steering keys: the game checks the exact character.

### Torpedoes and mines

| Key | Does |
|---|---|
| `1`–`6` | Fire bow tube 1–6 |
| `7`–`0` | Fire stern tube 7–10 (`0` is tube 10) |
| Esc | Open or close the bow torpedo doors (not while the forward torpedo room, system 7, is damaged) |
| `-` | Open or close the stern torpedo doors (not while the aft torpedo room, system 6, is damaged) |

A tube fires only if the doors at its end are open, it isn't still busy with its last shot, a torpedo is left (for a torpedo) and the sub is shallower than 60 ft. A tube loaded with a mine lays the mine instead.

### Screens and charts

| Key | Does |
|---|---|
| `P` | Periscope screen (from the bridge view or the map screen) |
| `C` | Bridge view, also from the map screen (only shallower than 15 ft) |
| `M` | Map and mine-control screen (from the main screen) |
| `G` | Plot your position on the chart |
| `S` | Plot the subtender's position, if it is afloat and in your quadrant (or you are on the map screen) |

All other keys are ignored.

### Outside the game screen

- At start-up the game asks for the month and day: four digits (month 00–12, day 00–31; nothing else is checked), then lower-case `y` to accept or `n` to type again. The torpedo/mine loadout dialog follows.
- TargetBook, History, radio messages and the Captain's Log wait for a key. History pages with any key and stops on Esc; a key pressed while a radio message is being sent cuts it short. TargetBook, History and the radio messages close without reading that key, so it then also acts as a game command.

## Mouse

Clicking the control panel works the same as the keys above. The panel buttons are the throttle slider, the electric/off/diesel buttons, the rudder and dive-plane cross, the periscope button and direction compass, the tube buttons and the door buttons.

The other windows (`handle_content_click`):

- Instruments: the Radar report.
- Damage window: the Exec report.
- Small chart: the map and mine-control screen.
- View: switch between periscope and bridge (to the bridge only shallower than 15 ft).
- On the map screen, the map returns to the main screen. The mine-control panel shows the ten tubes: clicking a tube switches it between torpedo and mine, taking a mine from the store or putting it back, and only while the tube isn't busy (`toggle_tube_load_from_click`).
