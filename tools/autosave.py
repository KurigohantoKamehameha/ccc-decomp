#!/usr/bin/env python3
"""Save exact matches from a runner output into src/.

usage: autosave.py BATCH.py RESULTS.out [DESCRIPTION]
RESULTS lines look like `func_X: M<i>`; i indexes the candidate list that tools/lm.py built
(the batch's variants first, then the same variants with -Xsched=1).
"""
import re
import runpy
import sys

cands = runpy.run_path(sys.argv[1])['CANDS']
desc = sys.argv[3] if len(sys.argv) > 3 else 'One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py).'
SCHED = '-O2 -Xc=cp -Xsched=1'
n = 0
for line in open(sys.argv[2]):
    m = re.match(r'(\w+): M(\d+)$', line.strip())
    if not m or m.group(1) not in cands:
        continue
    f, i = m.group(1), int(m.group(2))
    vs = cands[f]
    if i < len(vs):
        src, fl = vs[i], None
    else:
        src, fl = vs[i - len(vs)], SCHED
    head = ('//FLAGS:%s\n' % fl) if fl else ''
    with open('src/%s.cpp' % f, 'w') as fh:
        fh.write(head + '/* 0x%s — matches SNC 1.2.7503.0 %s.\n * %s */\n%s\n' % (f[5:], fl or '-O2 -Xc=cp', desc, src))
    n += 1
print(n, 'saved')
