#!/bin/sh
# Every mission of M: Mission > New Mission at level 6, with the clock set so that it picks mission n
# (difftest.py --action newmission), then lock-step. Each case checks that both programs loaded record n.
cd "$(dirname "$0")/../.."
for n in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    echo "### --action newmission --mission $n --set g_status+0x22:b=6 --passes 200 --max-alerts 6"
    out=$(python3 difftest.py --reuse-start --action newmission --mission $n --set g_status+0x22:b=6 \
          --passes 200 --max-alerts 6 2>&1 | grep -v '^  [DA][0-7] ' | grep -v '^coverage:')
    if echo "$out" | grep -q 'passes match byte for byte'; then
        echo "$out" | tail -15
    else
        echo "$out"
    fi
done
