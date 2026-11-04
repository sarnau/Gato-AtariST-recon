# Playing Gato well: strategy from the code

Advice that follows from the rules in [MECHANICS.md](MECHANICS.md), not from the manual's tactics. Every number here is what `GATO.PRG` actually uses. Distances are in the game's map units ÷ 10 unless noted, depths in feet. The keys are in [CONTROLS.md](CONTROLS.md); the bugs used below are in [BUGS.md](BUGS.md).

## Before you start

**Submarine Settings** (Settings › Submarine):

- **Consumption: pick Slow** for Battery, Fuel and Oxygen. The setting is a multiplier on how fast each one drains. A higher Battery setting also recharges faster on diesels, but a slow drain matters more.
- **Turn Rate: pick Medium**, not Fast. The dialog stores the two the wrong way round, so Medium is the fastest turn.
- **Dive Rate and Acceleration: Fast** for a sub that answers quickly.
- **Hull Strength: Strong.** Below 300 ft a strain counter grows until it reaches Hull Strength × 180, then damages a system. Strong gives you three times as long as Weak.
- **Diesel Depth: 30.** The diesels run shallower than Diesel Depth + 1 ft, so 30 lets you run them, and recharge, deeper.
- **Check every row before pressing OK.** The dialogs don't show the settings in force, only the choices last made in them, and OK applies everything shown. This matters most after loading a saved game.

**Ship Settings** (Settings › Ships):

- **Cruise Speed 8** keeps convoys slow and easy to catch.
- **Battle Speed and Turn Rate don't matter:** nothing reads them except the Radar Operator's speed report.
- **Aggressive** decides which classes hunt you. By default PT boats and destroyers do. **Opening the dialog and pressing Cancel clears every Aggressive box** (a bug), so no ship attacks until you open it again and press OK.

**Level and time of day:**

- Every level adds 20 to both detection scores, shrinks torpedo damage and hides more of the map. Enemy ships are drawn on the quadrant chart only below level 6, and on the patrol area chart only below level 3.
- **Night halves the range at which you can be seen** (Settings › Night time). Sound detection is unchanged.
- Below level 6, New Mission only picks from missions 1–15.

## Getting there

- **Use Rapid Sub for every transit.** The mission clock counts screen frames, not game time, so ten times the speed costs you no mission time. It is greyed out while a ship has you spotted.
- Suspending the game stops the mission clock too.
- **Missions 4–7, 14, 17, 19 and 20 have no time limit.** In the others the limit is 30–75 units of 3,600 frames (minutes at 60 Hz).
- **Stay off the shallows.** The shoal reaches up to 7 chart pixels (usually 1–4) beyond the drawn coast, invisible on the charts: there speed drops to a quarter and you can't dive. Land is exactly the island as drawn; on it the sub is lost.
- Run on **diesels** on the surface to recharge the battery, and switch to **electric** before you close with the enemy.
- **Backing up is free on the battery** (a bug): Reverse on electric uses no charge at all, while Stop still uses a little.
- **You are faster than the numbers say.** On a real ST the main loop is slow and the enemy ships get only a quarter to an eighth of the time the sub gets, so even a slow sub overtakes a "fast" convoy ([Timing](MECHANICS.md#timing)).

## Not being found

**Sound** is checked first, by any ship within 4,500 in three dimensions:

> noise = |throttle| × engine × 62 + random(0–100) + level × 20, heard when noise × 4,500 ÷ distance ≥ 780

- Engine is 0 with the power off, 1 on electric, 2 on diesels. **Diesels are twice as loud.**
- **Throttle 1 on electric** adds only 62. Throttle 4 on diesels adds 496 and is heard from about 2,900–3,400 at level 0.
- Even stopped you can be heard close in: within about 575 at level 0, about 1,600 at level 9.
- Depth counts in the distance (every foot as 10 units), so running deep helps: 100 ft adds 1,000. **Deep enough, you can't be heard at all**, even right under a ship: stopped or with the power off, below 58 ft at level 0, 116 ft at level 5, 162 ft at level 9; on the battery at throttle 1, below 94, 152 and 198 ft ([table](MECHANICS.md#how-ships-spot-the-sub)).

**Sight** is checked only if you weren't heard, by ships within 2,500 horizontally, and only when you are shallower than 45 ft:

- **Below 45 ft you can't be seen at all.**
- Between 20 and 45 ft you are visible only with the periscope up. Raise it briefly, then lower it.
- On the surface you are at your most visible: about 485 before the random and level terms, against 200 for a raised periscope.

## After you're spotted

Detection jumps to 18,000 and the ships record your **position and depth at that moment**. It then falls by one per frame. Rapid Sub, and a few menu items, come back once it drops below 14,400, about a minute later.

- **Hunting ships go to where you were, not where you are.** Leave the spot: gunfire and depth charges need the ship close to that last known position.
- **Change depth by at least 14 ft, and don't be heard again.** A depth charge is set to your last known depth and only damages within 140 in three dimensions, with every foot of depth counting as 10. So 14 ft of depth change alone puts you out of reach, but only while the ship can't hear you: each time it does, your last known depth is updated. Seen in Hatari: at level 0 a silent sub 15 ft below the last known depth was missed by 15; at level 5 the destroyer heard the same sub as it came in and its charges followed it down. Go deep enough to be inaudible (above), with the power off or at throttle 1.
- **Depth charges** only come when you are deeper than 25 ft. **Gunfire** only comes shallower than 30 ft, and never at level 0. All attacks share one 60-unit cooldown.
- Ships that aren't aggressive simply turn away from you within 5,000, so a convoy scatters once it knows where you are. Attack before you're detected.

## Attacking

- **Above level 0, be ready for a second shot.** Only at level 0 does one hit always sink: a hit does (51 − distance) + (9 − level) × 5, and measured hits did 22–69 at level 5 and mostly 10–30 at level 9.
- **Shoot at ships coming towards you or crossing, not running away.** A torpedo is only about twice as fast as a cruising destroyer, so a stern chase takes a long time.
- **Torpedoes fire only shallower than 60 ft**, with that end's doors open: Esc for the bow, `-` for the stern.
- **A tube stays busy for the torpedo's whole run**, 2,700 time units, even after a hit. Fire from different tubes instead of waiting on one.
- **Damage per hit.** A hit does (51 − d, with d capped at 50) + (9 − level) × (7 − hull hardness), where d is how far the torpedo is from the ship when the hit registers, not the range you fire from. A hit registers as soon as the torpedo comes inside the hit radius (50–200), so d is usually large and the first term small.
  - At level 0, any hit sinks any ship: at least 46 damage against at most 45 hit points.
  - At level 9 only the first term is left: a destroyer (45 hit points) needs d of 6 or less, a PT boat (37) 14 or less, so expect to need two or more hits.
  - Tankers have hull hardness 0, so at middle levels they die most easily.
- **The angle on the bow doesn't matter.** Because of a bug, the hit radius (50–200) depends on an unrelated ship's course, not your target's. A beam shot is no better than a bow shot, so take whatever shot gets you close.
- **Don't get too close on the surface:** a ship within 100 rams and sinks you if you are shallower than 25 ft. Between 25 and 40 ft it only wrecks the radar, and the periscope if it is up.

## Mines

- **Leave mines loaded in the tubes when you resupply.** The loadout sets the mine store without counting the tubes, so loaded mines come on top: 3 in the tubes plus 19:10 gave 13 mines in Hatari.
- A mine arms after 7,200 time units. Under Rapid Sub that fuse runs ten times faster.
- **Get away, or go below 30 ft, before it arms.** A live mine destroys the sub within ±91 when it is shallower than 30 ft.
- Live mines sink any enemy ship that comes within ±91, and those kills count toward Destroy missions too. Mines across a convoy's route do the work for you.
- **Mine missions need 8 mines in the target quadrant**, and each counts only once it has armed. Trade torpedoes for mines in the loadout (19:10 gives the most).

## Damage and resupply

- **Hull damage above 50 loses the sub.** Each damaged system adds its number + 1, so the dive planes (14), rudder (13) and engine room (12) hurt most, and the periscope (1) least. A system can only be damaged once.
- **Resupply:** come within 1,000 of the tender, shallower than 20 ft. Your heading hardly matters (a bug): just don't run within about 3° of parallel to it. You get full fuel and battery, all repairs and a new loadout. Move 1,000 away before you can resupply again.
- **Radio for help** sends the tender at double speed to a point 1,800 map units north-west of you, close enough to resupply when it arrives. It is lost if the radio is damaged or the tender is sunk.
- **Protect the tender.** An enemy within 2,000 of it alerts the whole fleet to the tender's position, and one within 200 sinks it. Don't torpedo it yourself.

## Finishing

After the task is done ("Return to allied area"), bring the sub back to **quadrants 1, 2, 6 or 7**, the bottom-left corner of the map, before the time limit runs out. A rescue needs the target quadrant's shallows, shallower than 15 ft.
