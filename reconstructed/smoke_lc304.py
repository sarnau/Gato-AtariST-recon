#!/usr/bin/env python3
"""Boot the reconstructed Lattice C 3.04 GATO.PRG and capture a smoke-test screen."""

from __future__ import annotations

import shutil
import sys
import argparse
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
sys.path.insert(0, str(TOOLS))
from hatari_check import HATARI, TOS, Hatari, find_text_base  # noqa: E402


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--warmup", type=int, default=200)
    parser.add_argument("--frames", type=int, default=1300)
    parser.add_argument("--enter-game", action="store_true",
                        help="enter 06/03, confirm, and dismiss the loadout dialog")
    parser.add_argument("--stop-at-loadout", action="store_true",
                        help="enter and confirm the date, but do not dismiss the loadout dialog")
    parser.add_argument("--original", action="store_true",
                        help="test the original GATO.PRG instead of the rebuilt program")
    args = parser.parse_args()
    build = ROOT / "reconstructed" / "lc304"
    label = "original" if args.original else "lc304"
    work = build / ("smoke-original" if args.original else "smoke")
    game_dir = work / "C" / "GATO"
    if work.exists():
        shutil.rmtree(work)
    game_dir.mkdir(parents=True)
    for source in (ROOT / "extracted" / "GATO").iterdir():
        if source.is_file():
            shutil.copy2(source, game_dir / source.name)
    if not args.original:
        shutil.copy2(build / "GATO.PRG", game_dir / "GATO.PRG")
    (work / "empty.cfg").write_text("")

    emulator = Hatari(str(work), HATARI, TOS, extra=Hatari.FAST + ("--debug-except", "address"))
    ok = False
    try:
        emulator.cmd("debug history on 4096")
        emulator.wait(args.warmup)
        emulator.fast(args.frames)
        initial_text_base = find_text_base(emulator)
        if args.enter_game or args.stop_at_loadout:
            emulator.type("0603\n")
            emulator.wait(30)
            emulator.type("y")
            emulator.wait(400)
            if args.enter_game:
                emulator.cmd("mouse abs 267 128")
                emulator.cmd("button left down")
                emulator.wait(10)
                emulator.cmd("button left up")
                emulator.cmd("mouse abs 300 120")
                emulator.wait(300)
        emulator_alive = emulator.proc.poll() is None
        text_base = find_text_base(emulator) if emulator_alive else 0
        guest_active = text_base == initial_text_base
        ink = emulator.screen_ink() if emulator_alive else 0
        emulator.shot(f"{label}-smoke")
        emulator.wait(5)
        shot = work / f"{label}-smoke.png"
        if shot.exists():
            shutil.copy2(shot, build / f"{label}-smoke.png")
        faults = [line for line in emulator.log().splitlines()
                  if "Address Error" in line or "Bus Error" in line]
        ok = emulator_alive and guest_active and not faults and ink > 0
        print(f"guest_active={guest_active} text_base=0x{text_base:x} "
              f"screen_nonzero_bytes={ink}")
        print(f"cpu_faults={len(faults)}")
        print(f"program={'original' if args.original else 'rebuilt'}")
        print(f"screenshot={build / f'{label}-smoke.png'}")
        print(f"result={'PASS' if ok else 'FAIL'}")
        if not ok:
            _, history = emulator.cmd("debug history 128")
            print("history:")
            print("\n".join(history))
    finally:
        emulator.quit()
    if not ok:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
