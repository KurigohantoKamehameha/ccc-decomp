#!/usr/bin/env python3
"""Field accesses of a global, collected from asm/0.s.

Follows the register that holds &GLOBAL (lui %hi + addiu %lo, plus addiu offsets and
moves) through each function in a straight-line scan and records every load and store
through it: offset, access width, signed/unsigned/float, and the functions using it.

  python3 tools/globalmap.py g_Save [--min-count 1]
Prints `offset size kind count functions...`, one line per offset and access kind.
"""
import argparse
import collections
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INS = re.compile(r'^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+([a-z0-9.]+)\s*(.*)$')
MEM = re.compile(r'^(-?(?:0x[0-9A-Fa-f]+|\d+))\((\$\w+)\)$')
KIND = {'lw': (4, 'i'), 'sw': (4, 'i'), 'lh': (2, 's'), 'lhu': (2, 'u'), 'sh': (2, 'i'),
        'lb': (1, 's'), 'lbu': (1, 'u'), 'sb': (1, 'i'), 'lwc1': (4, 'f'), 'swc1': (4, 'f'),
        'lv.s': (4, 'f'), 'sv.s': (4, 'f'), 'lv.q': (16, 'v'), 'sv.q': (16, 'v')}


def scan(name, glabel_body, target, out):
    base = {}
    for line in glabel_body.split('\n'):
        m = INS.match(line)
        if not m:
            continue
        op, args = m.group(1), [a.strip() for a in m.group(2).split(',')] if m.group(2) else []
        if op == 'lui' and len(args) == 2 and args[1] == '%%hi(%s)' % target:
            base[args[0]] = ('hi', 0)
            continue
        if op == 'addiu' and len(args) == 3:
            d, s, k = args
            lo = re.match(r'%%lo\(%s(?:\+(0x[0-9A-Fa-f]+|\d+))?\)$' % re.escape(target), k)
            if lo and base.get(s, (None,))[0] == 'hi':
                base[d] = ('ptr', int(lo.group(1) or '0', 0))
                continue
            if base.get(s, (None,))[0] == 'ptr' and re.match(r'^-?(0x[0-9A-Fa-f]+|\d+)$', k):
                base[d] = ('ptr', base[s][1] + int(k, 0))
                continue
        if op in ('or', 'addu', 'move') and len(args) >= 2:
            srcs = [a for a in args[1:] if a != '$zero']
            if len(srcs) == 1 and base.get(srcs[0], (None,))[0] == 'ptr':
                base[args[0]] = base[srcs[0]]
                continue
        if op in KIND and len(args) == 2:
            mm = MEM.match(args[1])
            if mm and base.get(mm.group(2), (None,))[0] == 'ptr':
                size, kind = KIND[op]
                off = base[mm.group(2)][1] + int(mm.group(1), 0)
                out[(off, size, kind if not op.startswith('s') or kind in 'fv' else 'i', op[0])].add(name)
            elif op[0] == 'l' and args and not op.startswith('lv'):
                lo = re.match(r'^%%lo\(%s(?:\+(0x[0-9A-Fa-f]+|\d+))?\)\((\$\w+)\)$' % re.escape(target), args[1])
                if lo and base.get(lo.group(2), (None,))[0] == 'hi':
                    size, kind = KIND[op]
                    out[(int(lo.group(1) or '0', 0), size, kind, 'l')].add(name)
            if op[0] == 'l' and args[0] in base:
                base.pop(args[0])
            continue
        if args and not op.startswith(('s', 'b', 'j')) and args[0] in base:
            base.pop(args[0])
        if op in ('jal', 'jalr'):
            for r in [r for r in base if r.startswith(('$a', '$t', '$v'))]:
                base.pop(r)


def collect(target):
    src = open(os.path.join(ROOT, 'asm', '0.s')).read()
    out = collections.defaultdict(set)
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel', src, re.M | re.S):
        if target in body:
            scan(name, body, target, out)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('target')
    ap.add_argument('--min-count', type=int, default=1)
    a = ap.parse_args()
    out = collect(a.target)
    for (off, size, kind, rw), fs in sorted(out.items()):
        if len(fs) >= a.min_count:
            print('0x%05X %2d %s %s %3d %s' % (off, size, kind, rw, len(fs), ' '.join(sorted(fs)[:4])))


if __name__ == '__main__':
    main()
