#!/bin/sh
# Every scenario and action of difftest.py, one after the other.
cd "$(dirname "$0")/../.."
run() { echo "### $*"; python3 difftest.py --reuse-start "$@" 2>&1 | grep -v '^  [DA][0-7] ' | tail -14; }
run --passes 400
run --passes 400 --near 15000 --max-alerts 3 --set g_status+0x22:b=5 --set g_status+0x4:l=18000
run --passes 400 --near 15000 --max-alerts 6 --set g_status+0x22:b=5 --set g_status+0x4:l=18000 --set GameState+0x3A4:l=9000
run --passes 400 --max-alerts 10 --set g_status+0x21:b=10 --set g_status+0x22:b=9 --set GameState+0x3A4:l=32000
run --start torp --passes 300 --max-alerts 6
run --scenario rescue --passes 300 --max-alerts 6
run --scenario complete --passes 250 --max-alerts 6
run --scenario resupply --passes 250 --max-alerts 6
run --action save --passes 120 --max-alerts 4
run --action load --passes 120 --max-alerts 4
run --action reports --passes 120 --max-alerts 4
run --action radio --passes 400 --max-alerts 4
run --action mines --scenario minefield --time-scale 10 --passes 300 --max-alerts 8
