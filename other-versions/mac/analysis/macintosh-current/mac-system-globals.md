# Shared Macintosh system globals

`DefineMacSystemGlobals.java` installs one consistent analysis model in CODE 1
through CODE 15. Names and widths come from the acquired 1985 Apple `SysEqu`
source distributed with the Consulair runtime, except for the three explicitly
identified Gato protection markers, the ROM version byte, and the derived IWM
q6L address.

The model includes the exception/autovectors touched by CODE 2; `SonyVars`,
`VIA`, `SCCRd`, `JRdAddr`, `JAdrDisk`, and `Key1Trans`; the official keyboard
globals `KeyLast`, `KeyTime`, `KeyRepTime`, `KeyThresh`, and `KeyRepThresh`;
`SoundLow` and Gato's two additional sound-buffer marker bytes; and the ROM and
IWM absolute targets.

Gato stores `$188` in its A5 global `copy_protection_clock`. That is not an
Apple low-memory variable. A long read there spans the low half of `KeyTime`
and the high half of `KeyRepTime`, apparently to obtain changing keyboard timing
state for the protection check. The model therefore keeps the canonical Apple
longs at `$186` and `$18a` and adds only the descriptive interior label
`copy_protection_keyboard_mix` at `$188`; it does not invent an overlapping
data definition.

The blocks are analysis-only. They make absolute references and types uniform
across independently imported CODE programs and do not add bytes to the
reconstructed application resources.
