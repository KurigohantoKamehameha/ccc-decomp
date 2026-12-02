#!/bin/sh
# usage: score.sh CANDS.py FUNC  -> mismatch count per candidate
cd /home/claude/ccc-decomp; . /opt/sncenv.sh
n=$(python3 -c "import runpy;print(len(runpy.run_path('$1')['CANDS']['$2']))")
i=0
while [ $i -lt $n ]; do
  cat > /opt/sncw5.py <<P
import runpy
CANDS={'$2':[runpy.run_path('$1')['CANDS']['$2'][$i]]}
P
  r=$(GCC_WORK=/opt/sncw5 GCC_FLAGSETS="${FL:--O2 CPP}" python3 tools/gccmatch.py /opt/sncw5o /opt/sncw5.py 2>&1 | tail -1)
  case "$r" in 1*) echo "$i MATCH";; *) echo "$i $(cut -c1-120 /tmp/gccmiss.txt | sed "s/^$2: v0 //")";; esac
  i=$((i+1))
done
