# CODE 2 low-memory globals

CODE 2 now has a dedicated `MAC_LOW_MEMORY` analysis block in Ghidra.  Every
absolute Macintosh low-memory location referenced by the segment is defined as
a four-byte pointer, with a primary symbol and an explanatory plate comment.

| Address | Name | Use in CODE 2 |
|---:|---|---|
| `$0008` | `BusErrVct` | Tests the high word of the bus-error vector before replacing debugger exception vectors. |
| `$000C` | `AddrErrVct` | Replaced with the ROM exception handler. |
| `$0010` | `IllInstVct` | Replaced with the ROM exception handler. |
| `$0014` | `ZeroDivVct` | Replaced with the ROM exception handler. |
| `$0018` | `ChkVct` | Replaced with the ROM exception handler. |
| `$001C` | `TrapVVct` | Replaced with the ROM exception handler. |
| `$0024` | `TraceVct` | Replaced with the ROM exception handler. |
| `$002C` | `Line1111` | Replaced with the ROM exception handler; also used as the base for the level 4–7 writes. |
| `$0070` | `AutoInt4` | Replaced with the ROM exception handler. |
| `$0074` | `AutoInt5` | Replaced with the ROM exception handler. |
| `$0078` | `AutoInt6` | Replaced with the ROM exception handler. |
| `$007C` | `AutoInt7` | Replaced with the ROM exception handler. |
| `$0134` | `SonyVars` | Dereferenced to obtain the active floppy-drive state. |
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

This also corrects three misleading reconstruction names without changing any
machine code:

- `$029E` is `Key1Trans`, not a debugger vector.
- `$0252` is `JAdrDisk`, not the general `.Sony` driver entry.
- hardware address `$00DFF9FF` is IWM `q6L`, not `q7L` (`IWM + $1800`).

`DefineCode2LowMemoryGlobals.java` applies the model, and
`AuditCode2LowMemoryGlobals.java` verifies the 18 symbols and data types during
every metadata replay.  The machine-readable result is
`code2-low-memory-audit.json`.
