# Macintosh structure gap audit

This audit distinguishes active fields, compiler alignment, zeroed unused
storage, and opaque legacy bytes. It uses the 178 application/runtime exports
available when the field audit was performed; the later `Signal` entry split
does not add any structure access,
the original disassembly, all 30 mission records, and all six save templates.
Atari names were considered only after a Macintosh access or file invariant
was established.

## Result

No executable Macintosh code accesses any of the ranges retained as
`padding_*`, `unused_*`, or `opaque_*`. Full-record file reads and writes copy
them, so the decoder must preserve them even when their meaning is unknown.

The second pass tested whether the nonzero opaque bytes could be promoted to
fields by correlating all 30 mission records, all six save templates, the
Macintosh access set, and the Atari layout. It could not. In particular:

- `ShipSlot`'s two ranges have many mutually incompatible bit patterns,
  including all `$ff`, address-like values, and fragments that vary while the
  same live ship fields remain equal. This is consistent with stale legacy or
  uninitialized storage, not a stable current-game field schema.
- Each of the three `Dial+0x24` words is constant across all six saves but has
  a different value (`$0000`, `$0040`, `$6601`). No dial code reads it, so the
  values do not justify a name.
- `PowerPanel+0x18` is always `$000200401d4e0000`, which is not a valid fourth
  panel rectangle, and `+0x21` is always `$ac`. Neither byte range participates
  in the three-button drawing or click loops.
- `Sub+0x333` is always 24. It is the odd byte between `radar_on` and an
  even-aligned `LevelGauge`, but its nonzero saved value prevents calling it
  compiler padding with certainty.

The Atari layout provides no independently testable semantics for these
ranges. They therefore remain deliberately opaque; promoting attractive
guesses would make the reconstruction less accurate.

The only unresolved `field_0x...` expressions in the pre-refresh Ghidra export
are not gaps:

- `Sub+0x0da` is `selected_tube`;
- `Sub+0x28a` is `tube_panel.stern_door_lamp`;
- `Sub+0x322` is `helm.centered_lamp`.

They result from the stale export predating the completed nested types.

| Structure range | Classification | Evidence and disposition |
|---|---|---|
| `GameState+0x000..0x0f1` | Legacy `ShipSlot` record | Parses exactly as a 242-byte `ShipSlot`, is byte-identical in Game0–Game5, and has plausible waypoint, position, course, class and armament fields. No code references it. Renamed `legacy_ship_record`; no semantic role is invented. |
| `MissionHeader+0x103`, `+0x107` | Alignment/padding | Zero in all 30 shipped missions; never addressed individually. Renamed `padding_103` and `padding_107`. |
| `ShipSlot+0x001..0x01e`, `+0x0d2..0x0d9` | Opaque legacy storage | Nonzero and variable in shipped mission records, but never read or written individually by current code. Preserved as `opaque_001` and `opaque_0d2`; calling it padding would be unjustified. |
| `Dial+0x024..0x025` | Opaque legacy storage | Required by the verified 38-byte stride. Values differ among the three dial instances but no code accesses the word. Preserved as `opaque_024`. |
| `PowerPanel+0x018..0x01f`, `+0x021` | Opaque legacy storage | Stable nonzero bytes in every save template; no drawing, input, or simulation routine references them. Preserved as `opaque_018` and `opaque_021`. |
| `Sub+0x002..0x009` | Zero padding | Zero in all six save templates and unreferenced. Renamed `padding_002`. |
| `Sub+0x333` | Opaque legacy byte | Stable value 24 in all save templates, but no instruction accesses it. It sits between byte-sized `radar_on` and the next aligned structure. Preserved as `opaque_333`, not claimed as padding. |
| `Sub+0x38c..0x38f` | Zero padding | Zero in every save and unreferenced, between long positions and short display positions. Renamed `padding_38c`. |
| `SubSettings+0x008`, `+0x00a` | Saved but unused settings | Values are `(2,2)` or `(2,3)` across the templates and are copied by save/load, but no gameplay or dialog instruction reads them. Renamed `unused_008` and `unused_00a`. |
| `SubCondition+0x00c..0x027` | Zero unused longs | All seven longs are zero in all saves and have no references. Renamed `unused[7]`. |
| `ShipSettings+0x011` | Alignment/padding | Zero in all saves and unreferenced. Renamed `padding_011`. |
| `MissionProgress+0x019` | Alignment/padding | Zero in all saves and unreferenced. Renamed `padding_019`. |
| Save file `+0x0f8f..0x0f9b` | Opaque file trailer | The same nonzero 13 bytes terminate all six 3,996-byte files. It lies outside every live structure and remains `file_trailing_hex`. |

## Consequences

- The C and Ghidra `GameState` layouts now begin with `ShipSlot
  legacy_ship_record`, while `sub` remains at offset 242 and the total remains
  3,658 bytes.
- Names no longer imply that nonzero legacy data is harmless compiler padding.
- The mission/save decoder continues to rebuild every original byte exactly.
- No field was assigned game semantics solely because its stored bytes were
  nonzero.

The adjacent A5 audit also corrected one non-gap global: `-$250(a5)` is
`mission_delta_ticks` and drives status, mission-clock, and laid-mine timers.
`-$244(a5)` is the shared unscaled/radar delta scratch value. The earlier C
model incorrectly gave the mine countdown a separate `ship_delta_ticks`.
The audit likewise establishes that `-$217(a5)` is the single
`periscope_view_dirty` flag used both by periscope drawing and `load_game`;
the previous `radar_needs_redraw` declaration had no separate Mac storage.
The adjacent `-$218(a5)` byte is the static `hit_reported` guard local to
`resolve_ship_contacts`.
