# CODE 2 low-memory globals

The common Macintosh definitions described in `mac-system-globals.md` are
installed in every executable CODE program. This document records the
additional CODE 2-specific evidence and semantics for those addresses.

CODE 2 now has a dedicated `MAC_LOW_MEMORY` analysis block in Ghidra.  Every
absolute Macintosh low-memory location referenced by the segment is defined as
a four-byte pointer, with a primary symbol and an explanatory plate comment.

| Address | Name | Use in CODE 2 |
|---:|---|---|
| `$0008` | `BusErrVct` | Tests the high word of the bus-error vector before replacing debugger exception vectors. |
| `$000C` | `AddrErrVct` | Replaced with the poison address `$0031000A`. |
| `$0010` | `IllInstVct` | Replaced with the poison address `$0031000A`. |
| `$0014` | `ZeroDivVct` | Replaced with the poison address `$0031000A`. |
| `$0018` | `ChkVct` | Replaced with the poison address `$0031000A`. |
| `$001C` | `TrapVVct` | Replaced with the poison address `$0031000A`. |
| `$0024` | `TraceVct` | Replaced with the poison address `$0031000A`. |
| `$002C` | `Line1111` | Replaced with the poison address; also used as the base for the level 4–7 writes. |
| `$0070` | `AutoInt4` | Replaced with the poison address. |
| `$0074` | `AutoInt5` | Replaced with the poison address. |
| `$0078` | `AutoInt6` | Replaced with the poison address. |
| `$007C` | `AutoInt7` | Replaced with the poison address. |
| `$0134` | `SonyVars` | Typed as `SonyVarsRec *`; `current_drive` is the word at offset `$12`. |
| `$01D4` | `VIA` | VIA base pointer used by the timer delay. |
| `$01D8` | `SCCRd` | SCC read-base pointer; `read_address_header` adds Apple's `aData` offset, 6. |
| `$022A` | `JRdAddr` | Sony driver read-address hook. |
| `$0252` | `JAdrDisk` | Sony driver address/select-disk hook. |
| `$029E` | `Key1Trans` | Keyboard translator hook, temporarily replaced with an `RTS` during the disk check. |

The names `SonyVars`, `VIA`, `SCCRd`, `Key1Trans`, `Line1111`, and
`AutoInt4`–`AutoInt7` come directly from Apple's 8 February 1985 `SysEqu.Txt`
shipped with the recovered Consulair sources.  `JRdAddr` and `JAdrDisk` are the
published names of two entries in the Sony driver's 15-entry low-memory hook
table (`$0222`–`$025A`).  The remaining exception names describe the standard
68000 vector assignments.

`SonyVars+$12` is no longer an inferred field. The Macintosh Plus ROM allocates
`$310` cleared bytes for `SonyVars` at ROM offset `$17D9E`, initializes the
word at `+$12` to drive 7 at `$17E08`, replaces it from an I/O parameter
block's `ioDrvNum` at `$18040`, and comments/uses it as the 1-based drive number
throughout the Sony driver. Ghidra therefore models the private allocation as
the sparse 784-byte `SonyVarsRec` with a signed word named `current_drive` at
offset `$12`.

`$0031000A` is not a ROM exception routine. It lies outside the RAM and ROM of
the 128K and 512K Macintosh, and can only be uncontrolled RAM on a sufficiently
expanded later machine. CODE 2 constructs it from `$00008009 + $00308001` and
installs it in debugger-relevant exception vectors so that the next exception
cannot enter the installed debugger. The source now calls it
`DEBUGGER_POISON_VECTOR`.

## Sony hook register contracts

The Plus ROM at `$185AC`–`$185FC` establishes the `JAdrDisk` contract: `D0.w`
selects the disk register, while the setup code produces `A0=IWM`,
`A1=SonyVars`, `A2=VIA`, and `D1` as the private-state offset for the selected
drive. CODE 2's `push_address_disk_entry` and `drive_command` now model `A0` as
the primary result and document the other live outputs.

The ROM's `JRdAddr` implementation at `$18C22` consumes the drive state in
`A1/D1` plus the `A2`, `A5`, and `A6` pointers prepared by CODE 2. It returns
the error in `D0.w`, decoded track/head in `D1.w`, sector in `D2.w`, and format
in `D3.w`. Since `seek_protection_track` tests the sector, Ghidra models
`read_address_header`'s primary result in `D2.w` and records the other three
outputs in its function comment.

## CODE 2 internal and absolute data

The formerly anonymous trampoline at `$10264` is now the 20-byte
`read_address_header` function. Six embedded objects are also typed:

| Address | Name | Type |
|---:|---|---|
| `$10028` | `saved_key1_trans` | procedure pointer |
| `$10174` | `read_parameter_block` | 64-byte `SonyReadParameterBlock` |
| `$101B4` | `sector_buffer` | byte pointer |
| `$10262` | `seek_attempts` | unsigned word |
| `$10278` | `address_mark` | unsigned long |
| `$1027C` | `address_buffer` | six unsigned bytes |

The absolute targets outside low memory are modeled in separate analysis-only
blocks: `SoundLow` and the markers at `$7FD00/$7FD02/$7FD04`,
`ROMVersionByte` at `$400009`, and the IWM `q6L` byte register at `$DFF9FF`.

This also corrects three misleading reconstruction names without changing any
machine code:

- `$029E` is `Key1Trans`, not a debugger vector.
- `$0252` is `JAdrDisk`, not the general `.Sony` driver entry.
- hardware address `$00DFF9FF` is IWM `q6L`, not `q7L` (`IWM + $1800`).

`DefineCode2LowMemoryGlobals.java` applies the model, and
`AuditCode2LowMemoryGlobals.java` verifies the 18 symbols and data types during
every metadata replay.  The machine-readable result is
`code2-low-memory-audit.json`. `EnsureCode2Functions.java`,
`DefineCode2Internals.java`, and `AuditCode2Model.java` cover the function,
embedded data, absolute targets, and their `code2-model-audit.json` report.
