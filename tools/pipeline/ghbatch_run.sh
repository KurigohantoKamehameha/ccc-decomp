#!/bin/bash
cd /home/claude/ccc-decomp; . /opt/sncenv.sh
for b in /opt/game/gb/b*.json; do
  [ -f $b.done ] && continue
  find /opt/snct -mindepth 1 -mmin +2 -delete 2>/dev/null
  RCB=$b GCC_BEST=$b.best GCC_MISS=$b.miss GCC_WORK=/opt/sncw7 GCC_FLAGSETS="-O2|-O2 -Xc=cp" python3 tools/gccmatch.py /opt/game/gb/out /opt/game/gb/batch.py > $b.log 2>&1 && touch $b.done
done
