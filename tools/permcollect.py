#!/usr/bin/env python3
"""Turn permuter score-0 outputs into a batch for exact verification.

usage: permcollect.py COLLECT_DIR OUT_BATCH.py
COLLECT_DIR/<func>/source.c (plain C from the permuter) and flags.txt. The source is wrapped in
extern "C" { } as the permuter's compile script does; tools/lm.py + the runner then re-check it
with resolved relocations before tools/autosave.py keeps it.
"""
import os
import sys

d, out = sys.argv[1:3]
C = {}
for f in sorted(os.listdir(d)):
    p = os.path.join(d, f, 'source.c')
    if not os.path.exists(p):
        continue
    src = open(p).read()
    fl = os.path.join(d, f, 'flags.txt')
    flags = open(fl).read().strip() if os.path.exists(fl) else '-O2 -Xc=cp'
    head = '' if flags == '-O2 -Xc=cp' else '//FLAGS:%s\n' % flags
    C[f] = [head + 'extern "C" {\n' + src + '\n}']
open(out, 'w').write('CANDS = %r\n' % C)
print(len(C), 'collected')
