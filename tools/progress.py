#!/usr/bin/env python3
"""Decomp progress: matched functions (src/*.cpp) against all functions in the game code.

usage: progress.py [--bar]
Game code = 0x08804000-0x0896E000 (IePSPlib + game; libraries after it are counted apart).
"""
import glob
import re
import sys

GAME_END = 0x0896E000
txt = open('asm/0.s').read()
funcs = {}
for size, addr in re.findall(r'^nonmatching \w+, (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M):
    funcs[int(addr, 16)] = int(size, 16)
done = set()
for f in glob.glob('src/*.cpp'):
    m = re.search(r'0x([0-9A-F]{8})', open(f).read())
    if m:
        done.add(int(m.group(1), 16))
game = {a: s for a, s in funcs.items() if a < GAME_END}
lib = {a: s for a, s in funcs.items() if a >= GAME_END}


def line(label, total, d):
    n, b = len(d), sum(total[a] for a in d if a in total)
    nb = sum(total.values())
    pct = 100.0 * b / nb
    bar = '█' * int(pct / 5) + ('▌' if pct % 5 >= 2.5 else '') 
    return '%-9s [%-20s] %6.3f%% of code  (%d / %d functions, %d / %d bytes)' % (
        label, bar, pct, n, len(total), b, nb)


print(line('game', game, done & set(game)))
print(line('libs', lib, done & set(lib)))
