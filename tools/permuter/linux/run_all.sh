#!/bin/bash
# usage: run_all.sh JOBS_DIR [parallel=4] [seconds_per_function=900] [first_n=all]
# Runs the permuter on every job in JOBS_DIR/index.txt (smallest score first), N at a time,
# each stopping at a match or after the time limit. Then run collect.sh.
J=$(realpath "$1"); N=${2:-4}; T=${3:-900}; K=${4:-100000}
P=${CCC_PERM:-$HOME/ccc-perm}; H=$(cd "$(dirname "$0")" && pwd)
export PATH="$P/bin:$PATH" CCC_PERM=$P CCC_SNC CCC_WIBO
for d in "$J"/func_*; do
  cp "$H/compile.sh" "$d/compile.sh"; chmod +x "$d/compile.sh"
  [ -f "$d/target.o" ] || mips-linux-gnu-as -EL -mips2 -32 -o "$d/target.o" "$d/target.s"
done
awk '{print $1}' "$J/index.txt" | head -n "$K" | \
  xargs -P "$N" -I{} sh -c 'ls -d "'"$J"'/{}"/output-0-* >/dev/null 2>&1 && exit 0; timeout '"$T"' "'"$P"'/venv/bin/python" "'"$P"'/permuter/permuter.py" "'"$J"'/{}" --stop-on-zero -j1 >"'"$J"'/{}/perm.log" 2>&1; echo "{} done"'
