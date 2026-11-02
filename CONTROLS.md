# Gato controls (Atari ST)

Every menu item and keyboard command in `GATO.PRG`, read from the menu dispatcher (`do_menu_command`), the keyboard handler (`do_key_command`) and the Ctrl-key table (`do_ctrl_key`). See [MECHANICS.md](MECHANICS.md) for what the controls do to the game, and [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf) for the PC version's manual, whose keys differ.

Most keys work by "clicking" a fixed point on the control panel, so a key does exactly what clicking that button does. That includes being ignored when the system behind it is damaged.

## Menus

| Menu | Item | Key | Does |
|---|---|---|---|
| Desk | About Gato | | Credits ("Atari ST version by Digital Illusions") |
| File | New Game | Ctrl+N | Start again from the saved start position (slot 0), then choose the torpedo/mine loadout |
| File | Game 1 … Game 5 | | Load or save that slot (GAME1–GAME5) |
| File | Quit | Ctrl+Q | Confirm, restore the palette and exit |
| Game | Suspend / Continue | | Pause and resume. Mouse clicks in the windows and keys are ignored while suspended |
| Reports | Radar | Ctrl+R | Contact report: each ship's distance and speed (detail depends on the level) |
| Reports | Exec | Ctrl+E | Executive Officer's status report: damage, supplies, detection |
| Reports | Target Book | | Identification pictures of each ship type and the subtender |
| Reports | Time Left | Ctrl+T | Mission time: limit, elapsed, left |
| Reports | Captain's Log | | Every ship sunk: name, type, tonnage and the date sunk ("MM/DD-1943", from the date typed in at the start), with the total tonnage |
| Reports | Growler's Flag | | Completed Destroy, Rescue and Mine missions |
| Settings | Level | Ctrl+L | Difficulty 0–9 |
| Settings | Sound | Ctrl+S | Sound on/off (ticked when on) |
| Settings | Day time / Night time | | Visual detection is halved at night; the view is drawn darker |
| Settings | Submarine | | Submarine Settings dialog (see FORMATS.md; has the Turn Rate bug) |
| Settings | Ships | | Ship Settings dialog (has the Tanker battle-speed bug) |
| Mission | New Mission | Ctrl+M | A random mission: 1–15 below level 6, 1–20 from level 6 |
| Mission | View Current | Ctrl+V | The current orders as a radio message. From level 8 the text isn't printed; you only hear the Morse code |
| Mission | Extra Missions… | | Needs the additional missions disk |
| Special | Rapid Sub | Ctrl+D | Time × 10. Switched off and greyed out while a ship has you spotted |
| Special | History | | The Gato-class history from the file `H` |
| Special | Radio for help | | MAYDAY; the subtender comes to just short of your position. Greyed out once the tender is sunk |

Ctrl+Alt+right Shift+N shows the hidden "Nancy - I Love You" message.

## Keys

Upper- and lower-case letters do the same, except `I`, `J`, `K` and `L`: lower case steers, upper case works the periscope.

### Speed and power

| Key | Does |
|---|---|
| `Y` | Throttle 4 (fastest) |
| `T` | Throttle 3 |
| `R` | Throttle 2 |
| `E` | Throttle 1 |
| `W` | Stop (throttle 0) |
| `Q` | Reverse (throttle −1) |
| `B` | Electric motors (battery) |
| `O` | Power off |
| `D` | Diesels (only shallower than Diesel Depth × 1,000 + 100, with fuel and an intact engine room) |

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
| Shift+`K` | Raise or lower the periscope *(inferred from where the key clicks)* |
| Shift+`I` | Look ahead |
| Shift+`L` | Look to starboard |
| `<` | Look astern |
| Shift+`J` | Look to port |

These are separate from the lower-case steering keys: the game checks the exact character.

### Torpedoes and mines

| Key | Does |
|---|---|
| `1`–`6` | Fire bow tube 1–6 |
| `7`–`0` | Fire stern tube 7–10 (`0` is tube 10) |
| Esc | Open or close the bow torpedo doors |
| `-` | Open or close the stern torpedo doors |

A tube fires only if its doors are open, it is loaded and the sub is shallower than 60 ft. A tube loaded with a mine lays the mine instead.

### Screens and charts

| Key | Does |
|---|---|
| `P` | Periscope screen |
| `C` | Bridge view (only shallower than 15 ft) |
| `M` | Map and mine-control screen |
| `G` | Plot your position on the chart |
| `S` | Plot the subtender's position, if it is afloat and in your quadrant (or you are on the map screen) |

## Mouse

Clicking the control panel works the same as the keys above. The panel buttons are the throttle slider, the electric/off/diesel buttons, the rudder and dive-plane cross, the periscope button and direction compass, the tube buttons and the door buttons. On the map screen, the mine-control buttons move mines between the store and the tubes *(inferred)*.
