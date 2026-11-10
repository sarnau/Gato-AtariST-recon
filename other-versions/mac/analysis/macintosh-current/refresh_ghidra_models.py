#!/usr/bin/env python3
"""Refresh the recovered type/data/ABI model for selected CODE programs."""

import sys

from replay_ghidra_metadata import HERE, PROTOTYPE_PROGRAMS, run_java, save_and_close


def main():
    programs = tuple(sys.argv[1:])
    if not programs:
        raise SystemExit("usage: refresh_ghidra_models.py CODE1.bin [CODE2.bin ...]")
    unknown = sorted(set(programs) - set(PROTOTYPE_PROGRAMS))
    if unknown:
        raise SystemExit("unknown executable CODE program(s): " + ", ".join(unknown))

    table_dir = str(HERE.parents[1] / "reconstructed" / "data" /
                    "code-resources")
    toolbox_header = str(HERE.parents[1] / "reconstructed" / "src" /
                         "mac_toolbox.h")
    for program in programs:
        run_java(program, "InstallGatoMacTypes.java")
        run_java(program, "DefineMacSystemGlobals.java")
        if program == "CODE2.bin":
            run_java(program, "DefineCode2LowMemoryGlobals.java")
            run_java(program, "DefineCode2Internals.java")
        run_java(program, "InstallGatoMacA5World.java", table_dir + "/CODE0.tsv")
        run_java(program, "LabelGatoMacData.java")
        run_java(program, "ApplyGatoMacA5Globals.java")
        run_java(program, "ApplyGatoMacRegisterPrototypes.java")
        run_java(program, "ApplyGatoMacRegisterPrototypes.java",
                 "A5 " + table_dir + "/CODE0.tsv")
        if program in ("CODE1.bin", "CODE5.bin", "CODE6.bin", "CODE9.bin"):
            run_java(program, "ApplyVerifiedLocalVariables.java")
        run_java(program, "ApplyGatoMacA5CallOverrides.java",
                 table_dir + "/CODE0.tsv")
        run_java(program, "AnnotateMacToolboxTraps.java", toolbox_header)
        run_java(program, "CancelPendingSyntheticAnalysis.java")
        save_and_close(program)


if __name__ == "__main__":
    main()
