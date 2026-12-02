#!/usr/bin/env python3
import re
import runpy
import sys

cands = runpy.run_path(sys.argv[1])['CANDS']
desc = sys.argv[3] if len(sys.argv) > 3 else 'One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py).'
SCHED = '-O2 -Xc=cp -Xsched=1'
import matches
rows = matches.load()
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
    with open('src/%s.cpp' % f, 'w') as fh:
        fh.write(src.strip('\n') + '\n')
    rows['src/%s.cpp' % f] = (int(f[5:], 16), 'SNC 1.2.7503.0', fl or '-O2 -Xc=cp')
    n += 1
matches.save(rows)
print(n, 'saved')
