#!/bin/bash
J=$(realpath "$1"); N=${2:-4}; T=${3:-900}; K=${4:-100000}
P=${CCC_PERM:-$HOME/ccc-perm}; H=$(cd "$(dirname "$0")" && pwd)
PY=${CCC_PY:-$P/venv/bin/python}; mkdir -p "$P/t"
export PATH="$P/bin:$PATH" CCC_PERM=$P CCC_SNC CCC_WIBO
for d in "$J"/func_*; do
  cp "$H/compile.sh" "$d/compile.sh"; chmod +x "$d/compile.sh"
  [ -f "$d/target.o" ] || mips-linux-gnu-as -EL -mips2 -32 -o "$d/target.o" "$d/target.s"
done
awk '{print $1}' "$J/index.txt" | head -n "$K" | \
  xargs -P "$N" -I{} sh -c 'ls -d "'"$J"'/{}"/output-0-* >/dev/null 2>&1 && exit 0; timeout '"$T"' "'"$PY"'" "'"$P"'/permuter/permuter.py" "'"$J"'/{}" --stop-on-zero -j1 >"'"$J"'/{}/perm.log" 2>&1; echo "{} done"'
