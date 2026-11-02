#!/bin/sh
# Run the commands in <workdir>/CMD.TXT under Hatari, with <workdir> as drive C:.
# Each CMD.TXT line is "C:\PROG.TTP| tail", CRLF-terminated. DKRUN.PRG (built from
# Bard's Tale recreated/tools/compiler/dkrun.s) runs them, logging to LOG.TXT and ERR.TXT.
#
#   tools/lcrun.sh build/lc304
#
# The emulated GEMDOS drive needs TOS 1.04 or later.
W=$(cd "${1:?usage: lcrun.sh <workdir>}" && pwd)
H=/Users/sarnau/Downloads/Hatari/hatari/build/src/hatari
CFG="/Users/sarnau/GitHub/Bards Tale/recreated/tools/compiler/hatari.cfg"
TOS="/Users/sarnau/Desktop/Retro/Atari ST/Atari TOS Images/TOS104US.ROM"
rm -f "$W/LOG.TXT" "$W/ERR.TXT"
"$H" --configfile "$CFG" --tos "$TOS" --harddrive "$W" --gemdos-drive C \
	--auto 'C:\DKRUN.PRG' >"$W/hatari.log" 2>&1 &
pid=$!
i=0
while [ $i -lt 120 ]; do
	grep -q '^done' "$W/LOG.TXT" 2>/dev/null && break
	/bin/sleep 1; i=$((i + 1))
done
kill $pid 2>/dev/null
cat "$W/ERR.TXT" 2>/dev/null
