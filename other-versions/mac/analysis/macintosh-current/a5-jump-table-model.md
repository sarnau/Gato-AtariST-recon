# A5 jump-table model

CODE 0 proves that Gato reserves `$1600` bytes below A5 and `$0460` bytes above
it. The above-A5 region begins with 32 bytes of application/loader state and is
followed by 136 eight-byte Segment Loader slots. Ninety-two slots are callable
functions and 44 are data entries.

The 68000 calls target `A5 + slot_offset + 2`, not the start of the slot. Before
a segment is loaded, those six bytes are `MOVE.W #segment,-(SP); _LoadSeg`;
the Segment Loader patches the entry for subsequent calls. Every unresolved
`pcRam0100...` call in the pre-model exports matched exactly one callable CODE 0
slot at this `+2` coordinate.

`InstallGatoMacA5World.java` creates two analysis-only blocks:

- `A5_GLOBALS_MODEL`: `$01000000..$010015ff`, exactly `$1600` bytes;
- `A5_JUMP_TABLE_MODEL`: `$01001600..$01001a5f`, exactly `$0460` bytes.

The callable entry of each function slot receives an RTS stand-in so Ghidra can
model a normal returning call. This byte is deliberately not presented as a
reconstruction of the runtime-patched jump instruction. The function's name,
return register, parameter registers, and source types come from the same
verified prototype ledger as the real segment function. Both synthetic creation
and prototype application run with generic auto-analysis disabled: analyzers
cannot add evidence to these artificial bodies and otherwise make project saves
wait on 92 needless functions per segment. Data slots receive labels but are not
made functions.

`ApplyGatoMacA5CallOverrides.java` adds a primary
`CALL_OVERRIDE_UNCONDITIONAL` reference to each matching `JSR displacement(A5)`.
This is not a guessed flow override: the destination is accepted only when the
signed displacement is exactly the callable `+2` entry of a decoded CODE 0
slot. It changes Ghidra's CALLIND presentation into an ordinary direct call and
therefore exposes the verified arguments and return register to the decompiler.

Evidence exports exclude functions at and above `$01000000`; the synthetic
stubs improve references in the real CODE resources but are not counted as
recovered functions.
