#!/bin/bash
# Twins pipeline after new matches: rename/immediate twins, then up to 3 padfix rounds on the misses.
# Matches land in $OUT (default /opt/game/twout); copy new ones into src/ yourself.
cd /home/claude/ccc-decomp; . /opt/sncenv.sh
OUT=${OUT:-/opt/game/twout}; W=${W:-/opt/sncw9}; FS="-O2 CPP|-O2|-O2 -Xc=cp"
find /opt/snct -mindepth 1 -mmin +2 -delete 2>/dev/null
cat > /tmp/twfam.py <<'P'
import runpy, io, contextlib, os
with contextlib.redirect_stderr(io.StringIO()):
    d = runpy.run_path('/home/claude/ccc-decomp/tools/twins/twins_imm.py')
T = d['d']['CANDS']; I = d['CANDS']
CANDS = {n: T.get(n, []) + I.get(n, []) for n in set(T) | set(I)}
P
GCC_BEST=/tmp/tw_b.json GCC_MISS=/tmp/tw_m.txt GCC_WORK=$W GCC_FLAGSETS="$FS" python3 tools/gccmatch.py $OUT /tmp/twfam.py 2>&1 | tail -1
for r in 1 2 3; do
  PF_BEST=/tmp/tw_b.json PF_MISS=/tmp/tw_m.txt GCC_BEST=/tmp/tw_b2.json GCC_MISS=/tmp/tw_m2.txt GCC_WORK=$W GCC_FLAGSETS="$FS" python3 tools/gccmatch.py $OUT tools/twins/padfix.py 2>&1 | tail -1
  python3 -c "
import json
a = json.load(open('/tmp/tw_b.json')); b = json.load(open('/tmp/tw_b2.json'))
for k, v in b.items():
    if isinstance(v, list) and isinstance(v[0], int) and (k not in a or v[0] < a[k][0]): a[k] = v
json.dump(a, open('/tmp/tw_b.json', 'w'))"
  cp /tmp/tw_m2.txt /tmp/tw_m.txt
done
