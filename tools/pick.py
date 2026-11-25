#!/usr/bin/env python3
"""List not-yet-matched functions in an address range, smallest first, with their code.

usage: pick.py LO HI [MAXSIZE] [COUNT]
"""
import glob
import re
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
maxsize = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x80
count = int(sys.argv[4]) if len(sys.argv) > 4 else 10
txt = open('asm/0.s').read()
done = {int(m.group(1), 16) for f in glob.glob('src/*.cpp') for m in [re.search(r'0x([0-9A-F]{8})', open(f).read())] if m}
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
