# Gato player's manual (Atari ST)

You command USS *Growler*, a Gato-class submarine in the Pacific in 1943. Orders come by radio from COMSUBPAC: sink a convoy, rescue a downed pilot, mine a harbour. You take the boat out, do the job without being sunk, and bring her home.

This manual is for the Atari ST version (Spectrum HoloByte, 1986, ST version by Digital Illusions). It was written from the program itself, because no ST manual is freely available. The PC version's manual describes a different game in many details, including the keys. For how the game works underneath, see [MECHANICS.md](MECHANICS.md); for every key and menu item, [CONTROLS.md](CONTROLS.md); for the screen in detail, [SCREEN.md](SCREEN.md).

## Getting started

### What you need

- An Atari ST with a colour monitor. The game runs only in **medium resolution** and stops with a message if the desktop is in any other.
- The Gato disk. The game is `GATO.PRG` in the `GATO` folder, with its data files beside it. Keep them together.
- If you want to save games, a disk that isn't write-protected.

### Starting the game

1. Set the desktop to medium resolution (Options › Set Preferences) if it isn't already.
2. Open the `GATO` folder and double-click `GATO.PRG`.
3. The title picture, a panther's head with the GATO logo, shows while the game loads.
4. The game asks for the date: "Please enter the month and day". The ST has no clock the game can use, so you type it in. Type four digits, month then day: `0603` for 3 June. Then press lower-case `y` to accept or `n` to type it again. The date is written into the Captain's Log against every ship you sink.
5. The Torpedo to Mine Ratio dialog appears (see below); choose and click OK.
6. The main screen appears. The sub is on the surface in quadrant 7, in allied waters, with the power off and no orders.

Nothing happens until you ask for orders. Choose **Mission › New Mission** (Ctrl+M) to get your first mission.

### The torpedo/mine loadout

The sub has 10 tubes and carries a mix of torpedoes and mines. You choose the mix in the **Torpedo to Mine Ratio** dialog. Each pair gives torpedoes : mines, and every torpedo you leave behind makes room for two mines.

![Torpedo to Mine Ratio dialog](screenshots/loadout-dialog.png)

| Choice | Torpedoes | Mines |
|---|---:|---:|
| 24:0 | 24 | 0 |
| 23:2 | 23 | 2 |
| 22:4 | 22 | 4 |
| 21:6 | 21 | 6 |
| 20:8 | 20 | 8 |
| 19:10 | 19 | 10 |

The dialog appears right after you enter the date when the game starts, when you start a new game (File › New Game), when you are given a mining mission, and each time you resupply from the sub tender. Mining missions need 8 mines, so pick 20:8 or 19:10 for those. For everything else, torpedoes are what you want.

## The screen

![The main screen](screenshots/main-screen.png)

The screen is split into five areas below the menu bar.

| Area | Where | Shows | Click it to |
|---|---|---|---|
| Instruments | top left | Radar scope, and the depth (feet), speed and heading (degrees) readouts | Get the Radar report |
| Quadrant chart | top middle | The quadrant you are in, seen from above: your track, the island if there is one, and (on easier levels) enemy ships | Open the map screen |
| Damage panel | top right | Your sub's compartments, each with a lamp that lights red when it is damaged | Get the Executive Officer's report |
| View | middle | The periscope or bridge view | Switch between periscope and bridge |
| Control panel | bottom | Everything you use to drive and fight the sub | Work the controls |

### The control panel

From left to right:

- **Depth, Speed and Heading dials.** The depth dial goes to 400 ft in one turn. A dial that has been damaged shows a cracked glass and stops working, and so does its readout in the instruments.
- **Batt and Fuel.** Battery charge (1000 when full) and diesel fuel (400 when full). The lamp beside each lights when it runs low.
- **Charge.** Lights red while the diesels are charging the battery.
- **Damage.** Lights red when something has been damaged.
- **Tubes and doors.** Tubes 7–10 (stern) in the top two rows and 1–6 (bow) in the bottom two. The button to the left of each group opens and closes the doors at that end. The number to the right is the torpedoes you have left. A tube that is busy is filled blue; a tube loaded with a mine shows `M`.
- **Throttle.** The slider marked A, F, 2, 1, S, R: flank, full, two-thirds, one-third, stop and reverse.
- **Helm cross.** Up and down arrows for the dive planes, left and right for the rudder, the centre button to straighten both.
- **Periscope.** The compass shows which way the periscope looks: click its top, right, bottom or left quarter to look ahead, to starboard, astern or to port. The button beside it raises and lowers the periscope.
- **Batt / Off / Diesel.** Choose electric motors, power off or diesels.
- **O2.** The oxygen gauge at the far right, with a lamp that lights when the air is running out.

### The map screen

![The map screen](screenshots/map-screen.png)

Press `M` or click the quadrant chart. The right of the screen becomes the **patrol area chart**: the whole theatre, 5 × 4 quadrants, with the islands and your track. The left becomes the **mine control** panel. The instruments and control panel stay where they are, so you can keep driving the sub from here.

Quadrants are numbered left to right, starting in the bottom row:

| | | | | |
|---|---|---|---|---|
| 16 | 17 | 18 | 19 | 20 |
| 11 | 12 | 13 | 14 | 15 |
| 6 | 7 | 8 | 9 | 10 |
| 1 | 2 | 3 | 4 | 5 |

**Allied waters are quadrants 1, 2, 6 and 7**, the bottom-left corner. North is up. Islands lie in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19.

Click the patrol area chart, or press `P`, to go back to the main screen.

### Distances

The game shows no distances in numbers. The handiest measure is the **chart mark**: the gap between two of the small white ticks round the edge of the quadrant chart. The ticks divide each side of a quadrant into five. This manual gives distances in chart marks.

## Controls

Most keys simply press a button on the control panel, so a key does exactly what the mouse would, and does nothing when the system behind it is damaged.

### Keys

| Key | Does |
|---|---|
| `Y` `T` `R` `E` | Throttle: flank, full, two-thirds, one-third |
| `W` | Stop |
| `Q` | Reverse |
| `B` | Electric motors (battery) |
| `O` | Power off |
| `D` | Diesels |
| `j` / `l` | Rudder left / right |
| `i` / `,` | Dive planes up (rise) / down (dive) |
| `k` | Centre rudder and dive planes |
| `K` (Shift+K) | Raise or lower the periscope |
| `I` / `L` / `<` / `J` | Look ahead / starboard / astern / port |
| `1`–`6` | Fire bow tube 1–6 |
| `7`–`9`, `0` | Fire stern tube 7–10 |
| Esc | Open or close the bow torpedo doors |
| `-` | Open or close the stern torpedo doors |
| `P` | Periscope view |
| `C` | Bridge view (only shallower than 15 ft) |
| `M` | Map and mine-control screen |
| `G` | Flash your position on the chart |
| `S` | Flash the sub tender's position on the chart |

Letters work in upper or lower case, except `I`, `J`, `K` and `L`: lower case steers, upper case works the periscope. **With Caps Lock on, those four keys work the periscope and you can't steer from the keyboard.** The steering keys form a cross: `i` above, `j` `k` `l` in the middle, `,` below.

### Menus

| Menu | Item | Key | Does |
|---|---|---|---|
| Desk | About Gato | | Credits |
| File | New Game | Ctrl+N | Start again from the beginning |
| File | Game 1 … Game 5 | | Load or save that slot |
| File | Quit | Ctrl+Q | Leave the game |
| Game | Suspend / Continue | | Pause and resume |
| Reports | Radar | Ctrl+R | The radar operator's report on nearby ships |
| Reports | Exec | Ctrl+E | The Executive Officer's report on the sub |
| Reports | TargetBook | | Pictures of each enemy ship type and your sub tender |
| Reports | TimeLeft | Ctrl+T | Time limit, time used and time left on this mission |
| Reports | Captain's Log | | Every ship you have sunk, with tonnage and date |
| Reports | Growler's Flag | | Missions completed, by type |
| Settings | Level | Ctrl+L | Difficulty 0–9 |
| Settings | Sound | Ctrl+S | Sound on or off |
| Settings | Day time / Night time | | Choose day or night |
| Settings | Submarine | | Your sub's performance |
| Settings | Ships | | The enemy's behaviour |
| Mission | New Mission | Ctrl+M | Ask for new orders |
| Mission | View Current | Ctrl+V | Read your current orders again |
| Mission | Extra Missions... | | Missions from an additional missions disk |
| Special | Rapid Sub | Ctrl+D | Run time ten times faster |
| Special | History | | The history of the Gato class |
| Special | Radio for help | | Call the sub tender to you |

Ctrl keys work with Ctrl alone held down, and do nothing while their menu item is greyed out. The full list, with every condition, is in [CONTROLS.md](CONTROLS.md).

### Mouse

Click any button on the control panel. Click the other windows as the table in [The screen](#the-screen) shows. On the map screen, click a tube on the mine control panel to switch it between torpedo and mine.

## Your first patrol

This walks you through one mission from start to finish. Set **Settings › Level** to 0 first: the enemy is easiest to find and every torpedo hit sinks.

1. **Get orders.** Choose Mission › New Mission. The radio message appears on a black screen, "TO: GROWLER, FROM: COMSUBPAC", tapped out in Morse if sound is on. Press a key to cut it short. Note the quadrant numbers.

   ![A mission's orders](screenshots/mission-orders.png)

2. **Plan the route.** Press `M` and find the quadrants on the patrol area chart. You start in quadrant 7.
3. **Start the diesels.** Press `D`. The Diesel lamp lights.
4. **Set speed and course.** Press `Y` for flank speed. Steer with `j` and `l`, then `k` to hold the course once the heading readout shows the one you want. Heading 0 is north (up the chart), 90 east.
5. **Speed up time.** Choose Special › Rapid Sub (Ctrl+D). Time now runs ten times faster, and the mission clock doesn't speed up with it. Watch your track grow on the chart.
6. **Look for the enemy.** At level 0 enemy ships show as white dots on the quadrant chart, and on the patrol area chart too. Ships within about 3½ chart marks show as dots on the radar scope; Reports › Radar (Ctrl+R) tells you how many there are and the nearest one's heading, speed and range.
7. **Go quiet before you close in.** Rapid Sub switches itself off the moment a ship spots you, so switch to the electric motors (`B`) before you get near, and slow to `E` or `R`.
8. **Dive to periscope depth.** Press `,` to dive and `k` to level off. Between 20 and 45 ft you are hidden from sight while the periscope is down. Raise the periscope (Shift+K) to look, and lower it again.
9. **Line up the shot.** Look ahead (Shift+I) and turn the sub until the target sits in the crosshair. Torpedoes run straight along your heading.
10. **Open the doors and fire.** Press Esc to open the bow doors, then fire a tube with `1`–`6`. A hit throws up a column of water; a sinking ship flashes red.
11. **Get away.** If they find you, change depth by at least 15 ft and leave the spot. See [Getting attacked](#getting-attacked).
12. **Go home.** When the task is done the message says "Return to allied area." Steer back to quadrant 1, 2, 6 or 7. "Congratulations, mission complete" (cut off on screen as "mission comple") ends the mission the moment you cross the line. Reports › Growler's Flag counts your completed missions and the Captain's Log lists what you sank. Then ask for the next one.

   ![Mission complete](screenshots/mission-complete.png)

   ![Growler's Flag](screenshots/growlers-flag.png)

   ![Captain's Log](screenshots/captains-log.png)

## Missions

There are 20 missions on the disk. **New Mission** picks one at random: from missions 1–15 below level 6, and from all 20 at level 6 and above. You can ask for a new mission at any time, except while a ship has you spotted; the old orders are simply replaced.

Every mission is one of three kinds:

| Kind | To succeed |
|---|---|
| **Destroy** | Sink the number of ships the mission requires, with torpedoes or mines |
| **Rescue** | Reach the shallows round the island in the target quadrant and come up to less than 15 ft there |
| **Mine** | Lay 8 mines in the target quadrant. Each counts only once it has armed |

After any of these, the game says "Return to allied area". The mission is complete when you are back in quadrants 1, 2, 6 or 7.

- **Time limits.** Most missions have one, from 30 to 75 minutes of real time (a little longer on a 50 Hz machine). Reports › TimeLeft shows how much you have; it is greyed out when the mission has none. Missions 4–7, 14, 17, 19 and 20 have no limit. The clock runs in real time, so Rapid Sub doesn't use it up faster, and it stops while the game is suspended. A rescue or a sinking after the limit doesn't count.
- **Read the orders carefully.** The orders name places and targets. Some orders that say "rescue" (missions 4 and 8) are really Destroy missions: you complete them by sinking ships. Where an order names several quadrants, the game checks only one of them.
- **From level 8** the orders come only in Morse, with no text. Mission › View Current (Ctrl+V) still shows them as text, so use that.
- **Extra Missions** asks for an additional missions disk. Without it, the item does nothing useful.
- **The enemy fleet is finite.** Each ship you sink is gone for good, and its name goes into the Captain's Log. Once about 80 ships are sunk, New Mission says "You sunk the entire enemy fleet" and gives no more orders.

## Finding and attacking ships

### Finding them

| Sensor | Range | Works |
|---|---|---|
| Quadrant chart | your quadrant | Enemy ships shown below level 6 |
| Patrol area chart | whole theatre | Enemy ships and live mines shown below level 3 |
| Radar scope and Radar report | about 3½ chart marks | Only shallower than 46 ft, and while the radar is undamaged |
| Periscope | about 3 chart marks | Periscope up, shallower than 51 ft |
| Bridge | about 3 chart marks | Shallower than 15 ft |

The radar scope is head-up: a ship dead ahead shows straight above the centre. Each new echo pings.

The periscope and bridge views show 45° either side of where you are looking. A ship dead ahead of the periscope sits in the crosshair. Nearer ships look bigger, and each ship class has its own silhouette from every angle; the TargetBook shows them. The sub tender, your own supply ship, is always shown on the charts.

### Torpedoes

- A torpedo runs straight along the sub's heading. Stern tubes fire the opposite way. Where the periscope is looking doesn't matter: **aim with the whole boat**. Look ahead and put the target in the crosshair for a bow shot; look astern for a stern shot.
- A torpedo runs for about 4 chart marks, then is gone.
- To fire, the doors at that end must be open (Esc for the bow, `-` for the stern), you must have torpedoes left, and the sub must be **shallower than 60 ft**.
- **A tube stays busy (blue) for the torpedo's whole run**, even after it hits. Fire the next shot from another tube.
- Open doors cost a little speed when you move toward that end, so close them when you aren't attacking.
- At low levels one hit sinks anything. **At higher levels a hit may only damage a ship**, and the damage adds up, so fire two or three torpedoes at each target. Tankers are the easiest to sink.

### Mines

1. Press `M` for the map screen.
2. On the mine control panel, click the tubes you want to load with mines. Each becomes inverted and "MINES LEFT" goes down by one. Click again to put the mine back.
3. Open the doors at that end and fire the tube to lay its mine where you are. That tube is busy for a while afterwards.

A mine arms some time after it is laid (faster in Rapid Sub, which speeds up everything but the mission clock). After that it sinks any ship that passes over it, and those sinkings count toward Destroy missions too. **It also sinks your own sub** if you pass over it shallower than 30 ft, so leave the area or go deep before it arms. You can have up to 10 mines laid at once.

## Getting attacked

Enemy ships listen for you and look for you all the time.

**They hear you** within about 4½ chart marks. The noise comes from your engines: the faster you go the louder you are, and diesels are twice as loud as the electric motors. Depth counts as distance, so running deep helps. Even stopped, you can be heard at very close range, and from farther away at higher levels.

**They see you** within about 2½ chart marks if you are on the surface, or at periscope depth with the periscope up. Below 45 ft you cannot be seen at all. At night (Settings › Night time) you are seen only at about half the distance.

When you are spotted:

- An alarm sounds, and the Exec reports "We've been detected".
- Rapid Sub switches off and is greyed out, with Level and New Mission. They come back about a minute later, if no ship spots you again.
- **Aggressive** ships (by default PT boats and destroyers) head for the place where they spotted you. The others turn away from you, so a convoy scatters once it knows you are there.

Aggressive ships attack where they **last saw you**, not where you are:

- **Gunfire** reaches you only shallower than 30 ft, and never at level 0.
- **Depth charges** come only when you are deeper than 25 ft, and they go off at the depth where you were last seen.

So after being spotted: **change depth by at least 15 ft and move away**. A charge set for 60 ft does nothing to a sub at 80 ft. But a ship that hears you on its way in learns your new depth, so go deep and slow: stopped or at throttle 1 on the battery, a sub below about 100 ft can't be heard at level 0 even right under a ship (at higher levels you need to go deeper, about 150 ft at level 5).

Other dangers:

- **Collision.** A ship passing over you shallower than 25 ft rams and sinks you. Between 25 and 40 ft it wrecks your radar, and the periscope if it is up.
- **Depth.** Below 300 ft the hull strains, and every so often something breaks. The Exec warns "Extreme Pressure on hull".
- **Running aground.** In the shallows round an island the sub slows to a quarter speed and can't dive. The charts don't show the shallows: they reach up to 7 chart pixels beyond an island's drawn coast (mostly 1–4). The land itself is exactly the island as drawn, and running onto it loses the sub. Give islands a wide berth; if you do run aground, just drive off at the reduced speed.

## Damage and repairs

Each hit damages one system and lights its lamp on the damage panel. The Damage box on the control panel flashes red.

| System | When damaged |
|---|---|
| Periscope | Lowered, no periscope view |
| Control room | (lamp also covers the gauges and radio) |
| Radar | No radar scope or report |
| Speed, depth or heading gauge | That dial and readout stop working |
| Aft torpedo room | Stern doors close and can't be opened |
| Forward torpedo room | Bow doors close and can't be opened |
| Radio | Radio for help is greyed out |
| Fuel tank | Fuel leaks away |
| Battery | No electric drive, no charging |
| Engine room | Diesels stop and can't be restarted |
| Rudder | Stuck where it is |
| Dive planes | Stuck where they are |

The systems lower in the table do more harm to the hull: losing the dive planes hurts the hull far more than losing the periscope. Reports › Exec (Ctrl+E) gives the hull's state: lightly, moderately, heavily or extremely damaged. **Too much hull damage and the sub is lost.** A system that is already broken can't be broken again.

Nothing is repaired at sea. Everything is fixed when you [resupply](#resupply-from-the-sub-tender).

If the sub is lost, the view cracks and the screen dissolves. Afterwards you can start again from the beginning or quit.

## Fuel, battery, air and resupply

| | Full | Used by | Refilled by |
|---|---|---|---|
| Battery | 1000 | Electric motors | Diesels, and resupply |
| Fuel | 400 | Diesels | Resupply only |
| Oxygen | marker at the top of the O2 gauge | Being deeper than 21 ft | Coming up to 21 ft or shallower |

- **Diesels** work only near the surface: shallower than the Diesel Depth setting (10, 20 or 30 ft). They are fast and recharge the battery (the Charge box flashes), but they are loud and use fuel. Diving below Diesel Depth stops them.
- **Electric motors** work at any depth and are quieter, but the sub goes only half as fast.
- **Oxygen** runs down while you are submerged. When the O2 lamp lights, come up. If it runs out, the crew dies.
- Warnings appear as the battery, fuel and oxygen get low, and the drive stops when its battery or fuel is empty.

### Resupply from the sub tender

Your **sub tender** is a friendly supply ship on a fixed route. Press `S` to see where it is (on the map screen it shows anywhere; on the main screen, only in your quadrant).

To resupply, come within about one chart mark of the tender, shallower than 20 ft. Then:

- the battery and fuel are pumped back up to full
- every damaged system is repaired
- the loadout dialog lets you rearm

To resupply again you must first move away and come back. Your heading doesn't matter, except that running almost exactly parallel to the tender can stop it working; turn a few degrees if nothing happens.

**Radio for help** (Special menu) sends a MAYDAY. The tender comes to you at double speed, close enough to resupply when it arrives. You can't call it once the radio is damaged or the tender has been sunk. The game stands still while the MAYDAY is tapped out in Morse, which takes a few minutes: press any key to cut it short.

**Look after the tender.** If an enemy comes close to it, the whole enemy fleet is alerted to its position; if one gets right up to it, the tender is sunk ("MAYDAY... SUBTENDER UNDER HEAVY ATTACK"). And don't torpedo it yourself.

## Saving and loading

Choose **File › Game 1** to **Game 5** and then **Load** or **Save**. A save stores everything: position, damage, mission, settings, the Captain's Log and the missions you have completed.

- The disk must not be write-protected. Saving overwrites the slot's file, which must already be on the disk; on the original disk all five are there.
- Some slots on the disk already hold games in progress. Saving over them replaces them.
- **After loading, the Settings dialogs show the wrong choices.** They show what you last picked in the dialog, not what the loaded game uses, and pressing OK applies what they show. Check every row before you press OK.
- **File › New Game** starts again from the beginning, as when the game was first loaded.

## Score and promotion

The ST version keeps no score and has no ranks. Your record is in two reports:

- **Captain's Log**: every ship you have sunk, with its name, type, tonnage and the date, and your total tonnage sunk. Ten ships to a page; press a key for the next.
- **Growler's Flag**: how many Destroy, Rescue and Mine missions you have completed.

Both are kept in your saved game.

## Settings

### Level

Settings › Level (Ctrl+L) sets the difficulty from 0 to 9. You can't change it while a ship has you spotted. Each level up:

- makes you easier to hear and to see
- makes enemy ships faster
- makes torpedo hits do less damage: at level 0 any hit sinks, at level 9 only a dead-centre hit does
- hides more of the map: enemy ships vanish from the patrol area chart from level 3 and from the quadrant chart from level 6

Also, enemy ships don't fire their guns at level 0; missions 16–20 come up only from level 6; and from level 8 orders come only in Morse.

### Sound, day and night

- **Sound** turns all sound on or off. With sound off, orders are printed but not sent in Morse.
- **Day time / Night time**: at night you are seen at only half the distance, and the view is dark. Night is the time for rescues and for surface attacks.

### Submarine Settings

![Submarine Settings](screenshots/submarine-settings.png)

| Row | Choices | Effect |
|---|---|---|
| Acceleration | Slow / Medium / Fast | How fast the sub picks up speed |
| Turn Rate | Slow / Medium / Fast | How fast the sub turns. **Medium is the fastest** (a bug swaps Medium and Fast) |
| Dive Rate | Slow / Medium / Fast | How fast the sub changes depth |
| Battery, Fuel, Oxygen | Slow / Medium / Fast | How fast each is used up. Slow lasts longest |
| Diesel Depth | 10 / 20 / 30 | How deep the diesels keep running, in feet |
| Hull Strength | Weak / Normal / Strong | How long the hull holds out below 300 ft |

### Ship Settings

![Ship Settings](screenshots/ship-settings.png)

| Row | Effect |
|---|---|
| Cruise Speed (8, 10, 24) | How fast enemy ships sail while they haven't found you. The game starts at 8 |
| Turn Rate | Has no effect |
| Battle Speed (per class) | Has no effect on the ships; it only changes the speed the radar operator reports |
| Aggressive (per class) | Whether that class hunts and attacks you once you are spotted. PT boats and destroyers to start with |

**Always close this dialog with OK, never Cancel.** Cancel switches off Aggressive for every class (a bug), so no ship attacks you until you open the dialog again and press OK. And, as with the submarine dialog, check every row: the dialog doesn't show the settings in force.

## Tips

- **Use Rapid Sub for every long run.** It costs no mission time. Don't use it at throttle 1 on the battery: the speed then jumps about so much that the sub creeps backwards.
- **Run on diesels on the surface** to get there and charge the battery. **Switch to electric** and slow down before you get near the enemy.
- **Stay below 45 ft when you aren't looking.** Raise the periscope briefly, then lower it.
- **Attack before you are spotted.** Once found, a convoy scatters and the escorts come for you.
- **After being spotted, change depth and move.** At least 15 ft up or down, away from the spot where they saw you, and deep and slow enough that they can't hear you again.
- **Use several tubes.** A tube is busy for the whole run of its torpedo.
- **Lay mines across a convoy's route** and let the ships run into them. Then get clear before the mines arm.
- **Use the night.** It halves the distance at which you can be seen.
- **Pick Slow consumption, Medium turn rate, Fast dive rate and acceleration, Strong hull and Diesel Depth 30** in Submarine Settings for the most forgiving sub.
- **Pick Cruise Speed 8** in Ship Settings to keep convoys slow and easy to catch.
- **Keep an eye on the O2 gauge** on long dives.
- **Avoid the shallows round islands** unless you are on a rescue.
- **Save before a big attack.**

More tactics, with the numbers behind them, are in [STRATEGY.md](STRATEGY.md).

## Known bugs worth knowing

The program has a few bugs that affect play. All are described in full in [BUGS.md](BUGS.md).

| Bug | What to do |
|---|---|
| Ship Settings: Cancel turns off every Aggressive box | Close the dialog with OK |
| With TOS 2.06 (later STs, the Mega STE), Ship Settings › OK crashes the game | Leave Ship Settings with Cancel on those machines, and tick the Aggressive boxes on a TOS 1.0x machine if you need them |
| Neither Settings dialog shows the settings in force | Check every row before OK, especially after loading a game |
| Submarine Settings: Turn Rate Medium and Fast are swapped | Pick Medium for the fastest turn |
| Ship Settings: the Tanker's Battle Speed changes the PT boats' | Harmless: Battle Speed only changes the radar report |
| The torpedo hit zone doesn't depend on your angle to the target | Don't wait for a beam shot; any close shot is as good |
| Ships in the periscope can be drawn in the wrong order | A far ship can hide a near one; check the radar |
| Clicking the very bottom of the throttle slider gives double reverse | Use `Q` for reverse |
| Ships zigzag round their course, wildly in Rapid Sub | Expect a weaving target |
| Enemy ships get only a fraction of the game time the sub gets | They are slower than their speed says: you can overtake a convoy |
| Reverse on the electric motors uses no battery | Back away on the battery for free |
| Late in a long campaign a ship can change class | A "PT boat" in the orders may turn up as a destroyer |
| Captain's Log dates from January to September print wrongly | Cosmetic: 06/03 shows as "60-3 -1943" |
| A ship on the shallows round some islands is steered onto the island | Don't expect ships to keep clear of the shoals |
| Under Rapid Sub the speed jumps about, at throttle 1 on the battery enough to back the sub up | Use a higher throttle, or switch Rapid Sub off |
| A resupply sets the mine store without counting mines already in the tubes | Leave mines loaded: they come on top of the new ones |
| Oxygen that comes down to exactly 0 never runs out | Don't count on it: one unit more and the crew dies |
| Loading a slot that has no saved game does nothing, without a message | Check the slot was saved first; an empty file is left behind |
| Some long messages are cut off | "…destroyed by a min" means a mine sank you; "…lack of o", oxygen |
| The key click and key repeat stay off after you quit | Reset them in the Control Panel, or reboot |
| Pauses are shorter on a fast or accelerated ST | Harmless |
