#!/usr/bin/env python3
"""Apply the reconstructed Dialog type and function signatures to Ghidra."""

from __future__ import annotations

import json
import sys
import urllib.parse
import urllib.request
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from ghidra_types import prototypes, script  # noqa: E402


URL = "http://127.0.0.1:8089"


def decompile(address: int) -> str:
    query = urllib.parse.urlencode({"function": f"0x{address:x}"})
    with urllib.request.urlopen(f"{URL}/force_decompile?{query}", timeout=180) as response:
        return json.load(response).get("decompiled", "")


def main() -> None:
    script(
        URL,
        [
            'st("/GATO/Toolbox", "Dialog", 118, new int[]{0}, '
            'new String[]{"u8[118]"}, new String[]{"data"}, '
            'new String[]{null});',
        ],
    )
    signatures = {
        0x12FB8: (None, "Dialog * open_dialog(DialogTree tree)"),
        0x1309A: (None, "void do_dialog(Dialog *dialog, int *exit_object)"),
        0x1310E: (None, "void close_dialog(Dialog *dialog)"),
    }
    prototypes(URL, signatures)
    with urllib.request.urlopen(f"{URL}/save_program", timeout=180) as response:
        print(response.read().decode().strip())

    expected = {
        0x12FB8: "Dialog * open_dialog(DialogTree tree)",
        0x1309A: "void do_dialog(Dialog *dialog,int *exit_object)",
        0x1310E: "void close_dialog(Dialog *dialog)",
    }
    for address, signature in expected.items():
        source = decompile(address)
        if signature not in source:
            raise RuntimeError(f"Ghidra did not retain {signature!r} at 0x{address:x}")
        print(f"0x{address:x}: {signature}")


if __name__ == "__main__":
    main()
