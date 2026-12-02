#!/usr/bin/env python3
import glob
import re
import sys

sys.path.insert(0, 'tools')
from target import lines_of

lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
maxsize = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x80
count = int(sys.argv[4]) if len(sys.argv) > 4 else 10
txt = open('asm/0.s').read()
sys.path.insert(0, 'tools')
import matches
done = matches.addresses()
cands = []
for name, size, addr in re.findall(r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M):
    a, s = int(addr, 16), int(size, 16)
    if lo <= a < hi and s <= maxsize and a not in done:
        cands.append((a, s, name))
cands.sort(key=lambda c: c[0])
for a, s, name in cands[:count]:
    print('== %s 0x%08X size 0x%X' % (name, a, s))
    for l in lines_of(name):
        print('   ' + re.sub(r'\s+', ' ', l))
