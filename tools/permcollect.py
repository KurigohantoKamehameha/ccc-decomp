#!/usr/bin/env python3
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
