# Current Macintosh analysis

This directory is the clean restart of the Macintosh reconstruction. Its
outputs are read directly from the original CODE resources in the `Gato_mac`
Ghidra project through MCP HTTP. The project also contains typed data programs
for CODE 0 and CODE 255 alongside executable CODE 1 through CODE 15.

Every program must report language `68000:BE:32:Macintosh` and variant
`Macintosh`. The exporter refuses to continue if either assumption is false.
The custom language decodes classic Macintosh A-line traps without modifying
the original bytes. Its default `align2_int32` compiler specification models
Consulair's documented four-byte, two-byte-aligned standard `int`.

Files named `CODE*.c` are evidence exports from Ghidra, not buildable or
approved reconstructed source. A function is promoted into `reconstructed/`
only after its Mac disassembly, decompilation, calls, constants, field offsets,
and control flow have been checked. Atari source may suggest a name or type but
is never evidence by itself.

Regenerate with Ghidra and its MCP HTTP server running:

```sh
python3 export_mcp_analysis.py
```

To refresh only selected evidence files without replacing the complete
manifest or function inventory, pass one or more program names:

```sh
python3 export_mcp_analysis.py CODE1.bin CODE9.bin
```

`apply_verified_names.py` contains the current name ledger.  Every row records
the Mac evidence used to accept an Atari-suggested name.  The replayable
`ghidra_scripts/InstallGatoMacTypes.java` script installs the independently
checked one-byte enums and packed Mac structure layouts under `/GatoMac`.
That model also includes complete mission/save/ship-list file records and the
verified sparse `A5GameGlobals` layout. `LabelGatoMacData.java` types embedded
sound/table data only when no data unit already exists. The 13 sounds use
five exact `SoundRecord16/22/226/264/520` layouts whose big-endian byte-count
header is verified against each original CODE payload; existing cleanup (in
particular CODE14 arrays and strings) is preserved. `AuditGatoMacData.java`
reports the live units at every verified embedded-data address.
`ApplyGatoMacA5Globals.java` attaches equates and non-destructive listing
comments to verified A5-relative operands, so offsets such as `-$1429(a5)` are
identified as `game_status.sound_on` without inventing an absolute A5 address.
`InstallGatoMacA5World.java` additionally creates clearly marked relocatable
globals and CODE 0 linker-table blocks at synthetic high addresses and sets A5
to the boundary between them. The globals block is exactly `$1600` bytes and
the above-A5 block is exactly `$0460` bytes; this fixes the former accidental
oversized allocation. Each callable CODE 0 slot is represented at its real
`A5 + slot + 2` entry coordinate and receives the corresponding verified
register prototype. This lets the
decompiler render accesses as real typed expressions such as
`a5_globals_model.game_status.sound_on` and calls by their semantic names
instead of `(*pcRam...)()`. `ApplyGatoMacA5CallOverrides.java` then installs a
primary direct-call override only where the instruction's A5 displacement
matches one of those verified CODE 0 entries, allowing ordinary typed calls
such as `create_and_set_port(&bounds, id, 2)`. The synthetic addresses and RTS bodies are analysis
coordinates and returning stand-ins, not claimed runtime bytes. See
`a5-jump-table-model.md`; the replay writes the complete linker-entry ledger to
`ghidra-replay-report.json` and operand results to `a5-binding-audit.json`.
`ghidra_scripts/ApplyGatoMacRegisterPrototypes.java` applies the verified
Consulair register calling convention to all named functions, including
non-D0 returns such as the arithmetic helpers' D1 results and pointer returns
in A0.
`ApplyVerifiedLocalVariables.java` persists the small evidence-backed set of
stack locals listed in `local-variable-recovery.md`. File, sound, Sony-driver,
and disk-eject records are summarized in `parameter-block-audit.md`.
`trap-effect-audit.md`,
`control-flow-warning-audit.md`, `segment-dependencies.md`, and
`function-binary-validation.md` are generated review ledgers for trap effects,
exceptional flows, segment coupling, and byte identity.
`ghidra_scripts/RepairGatoMacFunctionBodies.java` restores the complete CODE3
function ranges that Ghidra otherwise truncates at Macintosh Toolbox traps.
`RepairConsulairRuntimeBodies.java` gives the acquired official MacCLib
`pbCall` source its original name and 20-byte CODE1 body, excluding the static
sound parameter block that follows it.
`TypeCodeResource.java` installs typed CODE 0/255 headers and records, and
labels all 136 linker slots and 35 global initializers from the byte-exact
decoded tables. `AnnotateMacToolboxTraps.java` records the recovered C
prototype and OS-register or Toolbox-Pascal ABI class at every A-line
instruction without imposing unsafe call overrides. `ModelConsulairRuntimeFlows.java`
disassembles and names the internal `Signal` entry, marks its non-local return,
documents both divide-result registers, and explains the intentional
self-modifying `pbCall` trap bridge.

`replay_ghidra_metadata.py` is the complete idempotent replay and audit. It
types CODE 0/255, applies 180 semantic names and custom register-storage prototypes, clears only
the stale arithmetic-call flow overrides, installs the data model and embedded
data labels, saves and closes each completed program to stay below the MCP
provider's eight-program cache bound, and writes
`ghidra-replay-report.json` plus `flow-override-audit.json`. The latter should
contain only the two intentional signed-to-unsigned runtime tail branches.
`DefineMacSystemGlobals.java` installs a consistent Macintosh low-memory,
sound-buffer, ROM-version, and IWM model in every executable segment. CODE 2
then adds its segment-specific vector and Sony-driver evidence. See
`mac-system-globals.md`, `code2-low-memory.md`, and the generated audit data in
`ghidra-replay-report.json` and `code2-low-memory-audit.json`. Toolbox-Pascal
trap comments include argument-byte totals and result-slot widths as well as
the recovered wrapper prototype. `audit_live_traps.py` inventories the decoded
instructions independently of decompilation. The current reconciliation finds
1,121 literal A-line instructions versus 1,116 decompiled trap expressions:
eight live sites are omitted from C output, while three expressions are
introduced by typed call overrides. The exact functions, addresses, and trap
words are in `trap-effect-audit.md`. If MCP interrupts
a replay after the already-verified rename phase, `--resume` reuses the saved
name ledger while still reapplying and auditing every type and prototype.

`code-resource-audit.md` completely decodes CODE 0 and CODE 255 and identifies
the final three formerly anonymous MacCLib boundaries. The former
medium-confidence function matches are closed in
`medium-confidence-audit.md`. `reserved-field-audit.md` records the independent
access and on-disk analysis for every previously unnamed structure range.
`decompiler-artifact-audit.md` separates supported semantic cleanup from
cosmetic generated names; its JSON companion keeps per-program counts and
samples reproducible.

