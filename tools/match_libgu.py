#!/usr/bin/env python3
"""Name the statically linked libgu functions by the GE commands they emit.

usage: match_libgu.py PSPSDK_SRC_GU [--write]

Reference: pspsdk's open-source libgu (src/gu, BSD): each sceGu*.c emits a known set of GE
commands (sendCommandi/sendCommandf with names from guInternal.h). The game links Sony's
libgu, whose implementation differs but whose functions emit the same commands. For every
function in the libgu block (0x08995C68-0x089991A0) the commands it writes are collected
from `lui reg, CC00`-style constants (command << 24), following calls into small helpers,
and compared with the reference sets. Unique matches are printed (and with --write added
to symbols/symbol_addrs.txt unless the address is already named).
"""
import os
import re
import sys

import rabbitizer

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from prx import BASE  # noqa: E402

LO, HI = 0x08995C68, 0x089991A0
CAT = rabbitizer.InstrCategory.R4000ALLEGREX


def reference(gu):
    enum = {}
    for m in re.finditer(r'^\s*([A-Z_0-9]+)\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*,', open(os.path.join(gu, 'guInternal.h')).read(), re.M):
        enum[m.group(1)] = int(m.group(2), 0)
    ref = {}
    for f in os.listdir(gu):
        if not (f.startswith('sceGu') and f.endswith('.c')):
            continue
        src = open(os.path.join(gu, f)).read()
        cmds = {enum[n] for n in re.findall(r'sendCommand[if]\(\s*([A-Z_0-9]+)', src) if n in enum}
        cmds |= {int(n, 0) for n in re.findall(r'sendCommand[if]\(\s*(0x[0-9a-fA-F]+|\d+)\s*,', src)}
        if cmds:
            ref[f[:-2]] = frozenset(cmds)
    return ref


def functions():
    img = open('bin/jp_image.bin', 'rb').read()
    txt = open('asm/0.s').read()
    funcs = {}
    for name, size in re.findall(r'^nonmatching (\w+), (0x[0-9A-F]+)', txt, re.M):
        m = re.search(r'([0-9A-F]{8})$', name)
        addr = None
        if m and name.startswith('func_'):
            addr = int(m.group(1), 16)
        else:
            g = re.search(r'^glabel %s\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})' % re.escape(name), txt, re.M)
            addr = int(g.group(1), 16) if g else None
        if addr and LO <= addr < HI:
            funcs[addr] = (name, int(size, 16))
    return img, funcs


def emitted(img, funcs, addr, depth=0, seen=None):
    seen = seen if seen is not None else set()
    if addr in seen or addr not in funcs:
        return set()
    seen.add(addr)
    name, size = funcs[addr]
    cmds = set()
    for a in range(addr, addr + size, 4):
        w = int.from_bytes(img[a - BASE:a - BASE + 4], 'little')
        ins = rabbitizer.Instruction(w, vram=a, category=CAT)
        op = ins.getOpcodeName()
        if op == 'lui':
            imm = w & 0xFFFF
            if imm & 0xFF == 0 and imm >> 8 not in (0, 0x08, 0x09):   # cmd<<24, not an address
                cmds.add(imm >> 8)
        elif op == 'jal' and depth < 2:
            tgt = ins.getInstrIndexAsVram()
            if LO <= tgt < HI and funcs.get(tgt, ('', 0))[1] <= 0x100:
                cmds |= emitted(img, funcs, tgt, depth + 1, seen)
    return cmds


def main():
    ref = reference(sys.argv[1])
    img, funcs = functions()
    by_set = {}
    for n, s in ref.items():
        by_set.setdefault(s, []).append(n)
    found = {}
    for addr in sorted(funcs):
        c = frozenset(emitted(img, funcs, addr))
        if not c:
            continue
        names = by_set.get(c)
        if names and len(names) == 1:
            found[addr] = names[0]
    named = {}
    for addr, name in found.items():
        named.setdefault(name, []).append(addr)
    out = {a: n for n, l in named.items() if len(l) == 1 for a in l}
    # an internal helper can match its public wrapper's command set: keep names already given
    known = {a for a, (n, _) in funcs.items() if not n.startswith('func_')}
    out = {a: n for a, n in out.items() if a not in known}
    for a in sorted(out):
        print('0x%08X %-24s (was %s)' % (a, out[a], funcs[a][0]))
    print('%d of %d functions named' % (len(out), len(funcs)))
    if '--write' in sys.argv:
        path = 'symbols/symbol_addrs.txt'
        lines = open(path).read().splitlines()
        have = {int(m.group(1), 16) for m in (re.search(r'= (0x[0-9A-Fa-f]+);', l) for l in lines) if m}
        names = {l.split(' =')[0] for l in lines}
        for a in sorted(out):
            if a not in have and out[a] not in names:
                lines.append('%s = 0x%08X; // type:func  libgu, matched by GE commands' % (out[a], a))
        open(path, 'w').write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
