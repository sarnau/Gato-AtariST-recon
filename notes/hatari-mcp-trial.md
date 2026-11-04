# Hatari MCP trial with Gato (2026-11-04)

Server: `hatari` (uv project at `/Users/sarnau/Downloads/Hatari/hatari-mcp`), same patched
Hatari binary as `tools/hatari_check.py`. ROM: `../TOS104US.ROM` already existed next to
`hatari-mcp`, so no copy and no `HATARI_MCP_ROOT` was needed. Game copied to a scratch folder;
`extracted/` untouched.

## Sequence and wall-clock timings

| Step | Tool(s) | Time |
|---|---|---|
| Start ST medium, TOS 1.04 | `start(resolution="medium")` | under 5 s (the docstring warns "about 75 s"; not seen) |
| Mount the copy's parent as C: | `set_turbo(true)`, `mount_gemdos` (reboots) | ~8 s |
| Run `C:\GATO\GATO.PRG` | `run_program("C:\\GATO\\GATO.PRG")` (cold boot, autostart) | ~5 s, date prompt on screen |
| Date `0603`, Return, `y`, OK at 267,128 | `type_text`, `key_press`, `wait`, `mouse_click` | ~10 s, main screen |
| **Start to main screen** | | **about 28 s** |
| Mission > New Mission | `mouse_move(370,5)`, `wait`, `mouse_click(370,15)` | ~3 s; menu drops on hover, as on a real ST |
| `save_state("newmission")` | | instant, 210 KB |
| `restore_state` | | under 1 s; memory and screen came back |

## What worked

- start, status, screenshot (640x400, medium shown 1x2), set_turbo, mount_gemdos, run_program with an ST path,
  type_text, key_press, mouse_move, mouse_click, wait, save_state, restore_state, quit.
- `debug`: `m l`, `m`, `r`, `d`, `w` (memory write), `savebin` with an **absolute** path.
- GameState search: `debug savebin <abs>/ram.bin $10000 $e8000` and the same Python scan as
  `find_game_state` gave GameState at `$734c6`: battery 1,000,000, fuel 400,000, both 50,000 warning levels.
- Text base from `$4F2 -> +$28 -> basepage+8` = `$12596`; game_tick (Ghidra `0x133FC`) = `$15992`.
- `set_breakpoint("pc = $15992")` + `breakpoint_hits` counted hits; `once=True` works; `remove_breakpoint()` clears all.
- Experiment: wrote battery = 5 with `w`; the panel showed "Batt 0" with the warning lamp lit;
  `restore_state` put 1,000,000 back.
- `option("--frameskips 8")` was accepted at runtime ("applied").
- `debug("b ... :quiet :print GAMETICK")` and `debug("b ... :trace :once :file cmds.txt")` both work.
  Their output (the `GAMETICK` lines, and the `m` output of the `:file` commands) lands in the server's
  stderr capture `/tmp/hatari-mcp-<random>/debug.log`, which can be grepped from the host while the
  emulator runs. The folder is deleted on quit.

## Failed, or behaves differently from the scripts' socket

- No tool failed outright. Pitfalls:
- **The machine keeps running between tool calls**, in turbo, so `wait(53)` does not bound the time
  measured: VBL went from 30442 to 39166 across a few calls. To count hits per emulated second,
  read `status().vbls` before and after, or `pause()`. The scripts have the same problem but issue
  their commands back to back.
- `breakpoint_hits` returns only counts, never the `:print`/`:file` output; to see that, read `debug.log`.
  After a remove and re-add at index 1, one report named the new `:quiet :print` hits after the old
  `:trace` description ("breakpoint 1 pc = $15992 :trace -- 50 hit(s)"), although `list_breakpoints`
  showed only the `:quiet :print` one. The docstring says `:quiet` breakpoints are not counted, but these were (`:print` writes a record).
- Hatari's working directory is the `hatari-mcp` folder, so a relative `savebin ram.bin` would land
  in that repo. Use absolute paths.
- Each `debug` call reads 4 bytes as a hex text line; the scripts' `h.mem()` is the same idea. Bulk reads
  still need `savebin` and a host-side script.
- `run_program` makes the game the autostart for every later reset in that emulator (documented).
- `--frameskips` cannot be passed to `start`, only afterwards through `option`. Its effect was not measured.
- In my first try I used text base + 0x133FC as game_tick and got no hits. Ghidra addresses are
  based at 0x10000 (`Hatari.g()`), so the address is text base + 0x33FC. Only my arithmetic was wrong;
  the tools were fine.

## Recommendation

Use the MCP tools for **interactive exploration**: looking at the screen after each step, clicking
through menus and dialogs, poking a value with `w`, checking a hypothesis with a one-off breakpoint,
and save/restore around destructive tries (restore takes under 1 s; a fresh boot takes about 28 s). The screenshots alone
make it much faster than writing a script step blind.

Keep `tools/hatari_check.py` / `hatari_play.py` for **repeatable checks and anything quantitative**:
parallel jobs, long timed runs, bulk RAM scans, and counting `:print` lines per VBL. Each MCP call is
a model round trip, so they suit short sessions, not runs of thousands of steps. Once the MCP
tools have found something, encode it as a check in the scripts.
