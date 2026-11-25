#!/bin/bash
# Run the permuter on every function folder in D:\CCC\perm (or the ones named), one after another.
# usage: [THREADS=N] bash /mnt/d/CCC/tools/wsl_perm.sh [MINUTES_PER_FUNCTION] [func_XXXXXXXX ...]
# Results: D:\CCC\perm\<func>\output-<score>-<n>\ (score 0 = exact match), log in D:\CCC\perm\perm.log
MIN=${1:-60}; shift || true
P=/mnt/d/CCC/perm
J=${THREADS:-$(nproc)}
cd $P
FUNCS="$@"; [ -n "$FUNCS" ] || FUNCS=$(ls -d func_* 2>/dev/null)
for f in $FUNCS; do
  [ -f $P/$f/target.s ] || continue
  ls -d $P/$f/output-0-* >/dev/null 2>&1 && { echo "$f already matched"; continue; }
  cp ~/ccc/compile.sh $P/$f/compile.sh
  mips-linux-gnu-as -EL -mips2 -32 -o $P/$f/target.o $P/$f/target.s
  echo "$(date '+%F %T') $f start (${MIN} min, $J threads)" | tee -a $P/perm.log
  timeout ${MIN}m python3 ~/ccc/permuter/permuter.py $P/$f -j$J --stop-on-zero > $P/$f/permuter.out 2>&1
  best=$(ls -d $P/$f/output-* 2>/dev/null | sed 's/.*output-\([0-9]*\)-.*/\1/' | sort -n | head -1)
  echo "$(date '+%F %T') $f done, best score ${best:-none}" | tee -a $P/perm.log
done
