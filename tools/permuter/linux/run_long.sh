#!/bin/bash
J=$(realpath "${1:?usage: run_long.sh JOBS_DIR [parallel]}")
N=${2:-$(( $(nproc) > 2 ? $(nproc) - 1 : 1 ))}
H=$(cd "$(dirname "$0")" && pwd)
T=${CCC_TOOLS:-$HOME/ccc-tools}
export CCC_SNC=${CCC_SNC:-$T/snc} CCC_WIBO=${CCC_WIBO:-$T/wibo}
bash "$H/setup.sh" | tail -1 | grep -q "setup OK" || { echo "setup failed: run setup.sh to see why"; exit 1; }
cp "$J/index.txt" "$J/index.all"
for T_RUN in 600 1800 3600 7200 14400; do
  awk '{print $1}' "$J/index.all" | while read f; do
    ls -d "$J/$f"/output-0-* >/dev/null 2>&1 || grep "^$f " "$J/index.all"
  done > "$J/index.txt"
  left=$(wc -l < "$J/index.txt")
  [ "$left" -eq 0 ] && break
  echo "$(date '+%F %T') round: $left functions, $T_RUN s each, $N at once"
  bash "$H/run_all.sh" "$J" "$N" "$T_RUN" > "$J/round_$T_RUN.log" 2>&1
  bash "$H/collect.sh" "$J"
done
cp "$J/index.all" "$J/index.txt"
bash "$H/collect.sh" "$J"
echo "$(date '+%F %T') finished. Send back $J/results (zip it)."
