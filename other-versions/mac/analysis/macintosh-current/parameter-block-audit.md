# Macintosh parameter-block audit

The executable segments contain one persistent application-owned I/O parameter
block and seven independently verified temporary or driver parameter blocks.
Their sizes and field accesses come from the Macintosh instructions; the
Atari reconstruction was not used as layout evidence.

| Segment | Address/function | Storage | Recovered type | Evidence |
|---|---|---|---|---|
| CODE1 | `$00010236` `sound_write_parameter_block` | static | `IOParam` (50 bytes) | `play_sound` fills `ioRefNum`, `ioBuffer`, `ioReqCount`, and calls the MacCLib `pbCall` bridge with `_Write` |
| CODE1 | `fs_open`, stack `-44` | automatic | `IOOpenParam` (32 bytes) | exact 32-byte allocation and `_Open` field use |
| CODE1 | `fs_read`, stack `-54` | automatic | `IOParam` (50 bytes) | exact 50-byte allocation and `_Read` field use |
| CODE1 | `fs_write`, stack `-54` | automatic | `IOParam` (50 bytes) | exact 50-byte allocation and `_Write` field use |
| CODE1 | `fs_close`, stack `-26` | automatic | `IOParamHeader` (26 bytes) | exact 26-byte allocation and `_Close` header use |
| CODE1 | `set_file_position`, stack `-54` | automatic | `IOParam` (50 bytes) | exact 50-byte allocation and `_SetFPos` fields |
| CODE2 | `$00010174` `read_parameter_block` | static | `SonyReadParameterBlock` (64 bytes) | hand-written copy-protection code fills Sony-driver read/seek fields before the `pbCall` trap bridge |
| CODE6 | `eject_game_disks`, stack `-50` | automatic | `CntrlParam` (50 bytes) | exact 50-byte allocation, `ioVRefNum`, `ioCRefNum = -5`, `csCode`, and `_Control` |

The scan found no additional static `pbCall` operand in CODE1–CODE15. Ordinary
Toolbox calls use the Pascal stack ABI and are modeled as trap effects rather
than falsely typed as File Manager parameter blocks.
