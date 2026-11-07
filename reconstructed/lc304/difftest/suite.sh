#!/bin/sh
# Every scenario and action of difftest.py, one after the other.
cd "$(dirname "$0")/../.."
# COVERAGE=1 also records which of the rebuild's functions each case ran (coverage_report.py adds them up).
# A case that matched keeps its last 15 lines; one that did not keeps all of its output (the screen
# comparisons, the stalls answered, every differing pass), for finding out why.
run() {
    echo "### $*"
    set -- "$@" ${COVERAGE:+--coverage "$(echo "$*" | tr -cs 'A-Za-z0-9' '_' | sed 's/^_*//;s/_*$//')"}
    out=$(python3 difftest.py --reuse-start "$@" 2>&1 | grep -v '^  [DA][0-7] ' | grep -v '^coverage:')
    if echo "$out" | grep -q 'passes match byte for byte'; then
        echo "$out" | tail -15
    else
        echo "$out"
    fi
}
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
run --action periscope --scenario approach --passes 500 --max-alerts 8
run --action screens --passes 400 --max-alerts 6
run --action settings --scenario approach --near 40000 --passes 600 --max-alerts 8
run --action rapid --time-scale 10 --passes 700 --max-alerts 10
run --scenario charges --set g_status+0x22:b=0 --answers 271:112,267:128 --passes 400 --max-alerts 8
run --scenario charges --set g_status+0x22:b=5 --answers 271:112,267:128 --passes 400 --max-alerts 8
run --scenario charges --set g_status+0x22:b=9 --answers 271:112,267:128 --passes 400 --max-alerts 8
run --scenario oxygen --answers ret,271:112,267:128 --passes 300 --max-alerts 8
run --scenario timeout --passes 300 --max-alerts 8
run --scenario land --answers ret,ret,271:112,267:128 --passes 600 --max-alerts 8
run --action panel --passes 200 --max-alerts 6
run --action ctrlkeys --passes 150 --max-alerts 4
run --action mission --passes 300 --max-alerts 6
run --action mission --set g_status+0x22:b=8 --passes 300 --max-alerts 6
run --start torp --scenario plume --passes 300 --max-alerts 6
run --scenario charges --set g_status+0x22:b=0 --answers 367:112 --passes 400 --max-alerts 4
