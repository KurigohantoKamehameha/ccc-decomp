#!/bin/bash
# Run the permuter on the function folders in D:\CCC\perm, in the order of perm/order.txt when present.
# usage: [THREADS=N] bash /mnt/d/CCC/tools/wsl_perm.sh [MINUTES_PER_FUNCTION] [func_XXXXXXXX ...]
# Each folder may hold flags.txt (compiler flags for that function).
# Results: D:\CCC\perm\<func>\output-<score>-<n>\ (score 0 = exact match), log in D:\CCC\perm\perm.log
MIN=${1:-10}; shift || true
P=/mnt/d/CCC/perm
J=${THREADS:-$(nproc)}
cd $P
FUNCS="$@"
if [ -z "$FUNCS" ]; then
  if [ -f order.txt ]; then FUNCS=$(tr -d '\r' < order.txt); else FUNCS=$(ls -d func_* 2>/dev/null); fi
fi
for f in $FUNCS; do
  [ -f $P/$f/target.s ] || continue
  ls -d $P/$f/output-0-* >/dev/null 2>&1 && { echo "$f already matched"; continue; }
  FL=$( [ -f $P/$f/flags.txt ] && tr -d '\r' < $P/$f/flags.txt || echo "-O2 -Xc=cp" )
  cat > $P/$f/compile.sh <<EOS
#!/bin/bash
IN="\$1"; OUT="\$3"
TMP=\$(mktemp --suffix=.c)
{ printf 'extern "C" {\n'; cat "\$IN"; printf '\n}\n'; } > "\$TMP"
~/ccc/wibo ~/ccc/snc/pspsnc.exe $FL -c "\$TMP" -o "\$OUT" >/dev/null 2>&1
R=\$?; rm -f "\$TMP"; exit \$R
EOS
  chmod +x $P/$f/compile.sh
  mips-linux-gnu-as -EL -mips2 -32 -o $P/$f/target.o $P/$f/target.s
  echo "$(date '+%F %T') $f start (${MIN} min, $J threads, $FL)" | tee -a $P/perm.log
  timeout ${MIN}m python3 ~/ccc/permuter/permuter.py $P/$f -j$J --stop-on-zero > $P/$f/permuter.out 2>&1
  best=$(ls -d $P/$f/output-* 2>/dev/null | sed 's/.*output-\([0-9]*\)-.*/\1/' | sort -n | head -1)
  echo "$(date '+%F %T') $f done, best score ${best:-none}" | tee -a $P/perm.log
done
