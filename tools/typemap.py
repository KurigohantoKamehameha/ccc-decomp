#!/usr/bin/env python3
"""Field accesses of a struct type, collected from the functions of its class.

The object is the first argument ($a0) of every function named PREFIX_* (and of any
function given with --also); its register is followed through moves and addiu
offsets in a straight-line scan, as tools/globalmap.py does for globals.

  python3 tools/typemap.py Layout [--also func_088B6B04 ...] [--fill include/game/layout.h]
Prints `offset size kind count functions`. With --fill, the char pad arrays of the
struct named PREFIX in that header are replaced by the fields found inside them
(named fXXX by offset; existing members and offsets are kept).
"""
import argparse
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from globalmap import INS, MEM, KIND


def scan(name, body, out):
    base = {'$a0': 0}
    for line in body.split('\n'):
        m = INS.match(line)
        if not m:
            continue
        op, args = m.group(1), [a.strip() for a in m.group(2).split(',')] if m.group(2) else []
        if op == 'addiu' and len(args) == 3 and args[1] in base and re.match(r'^-?(0x[0-9A-Fa-f]+|\d+)$', args[2]):
            base[args[0]] = base[args[1]] + int(args[2], 0)
            continue
        if op in ('or', 'addu', 'move') and len(args) >= 2:
            srcs = [a for a in args[1:] if a != '$zero']
            if len(srcs) == 1 and srcs[0] in base:
                base[args[0]] = base[srcs[0]]
                continue
        if op in KIND and len(args) == 2:
            mm = MEM.match(args[1])
            if mm and mm.group(2) in base:
                size, kind = KIND[op]
                if op[0] == 's' and kind not in 'fv':
                    kind = 'i'
                out[(base[mm.group(2)] + int(mm.group(1), 0), size, kind)].add(name)
            if op[0] == 'l' and args[0] in base:
                base.pop(args[0])
            continue
        if args and not op.startswith(('s', 'b', 'j')) and args[0] in base:
            base.pop(args[0])
        if op in ('jal', 'jalr'):
            for r in [r for r in base if r.startswith(('$a', '$t', '$v'))]:
                base.pop(r)


def collect(prefix, also=()):
    src = open(os.path.join(ROOT, 'asm', '0.s')).read()
    out = collections.defaultdict(set)
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel', src, re.M | re.S):
        if name.startswith(prefix + '_') or name in also:
            scan(name, body, out)
    return out


CT = {(1, 's'): 'signed char', (1, 'u'): 'unsigned char', (1, 'i'): 'unsigned char',
      (2, 's'): 'short', (2, 'u'): 'unsigned short', (2, 'i'): 'short',
      (4, 'i'): 'int', (4, 's'): 'int', (4, 'u'): 'int', (4, 'f'): 'float'}


def pick(out):
    """offset -> (size, ctype), the widest access, then the most common kind."""
    by = collections.defaultdict(collections.Counter)
    for (off, size, kind), fs in out.items():
        if size in (1, 2, 4):
            by[off][(size, kind)] += len(fs)
    res = {}
    for off, c in by.items():
        size = max(s for s, _ in c)
        kinds = collections.Counter({k: n for (s, k), n in c.items() if s == size})
        if size == 4 and kinds.get('f', 0) and kinds.get('f', 0) >= sum(kinds.values()) - kinds['f']:
            k = 'f'
        elif size < 4 and kinds.get('s') and not kinds.get('u'):
            k = 's'
        elif size < 4 and kinds.get('u'):
            k = 'u'
        else:
            k = 'i'
        if off % size == 0:
            res[off] = (size, CT[(size, k)])
    return res


def fill(header, tname, fields):
    text = open(header).read()
    m = None
    for pat in (r'typedef struct %s \{\n(.*?)\n\} %s;' % (tname, tname),
                r'typedef struct \w*\s*\{\n(.*?)\n\} %s;' % tname,
                r'struct %s \{\n(.*?)\n\};' % tname):
        m = re.search(pat, text, re.S)
        if m:
            break
    if not m:
        sys.exit('no typedef struct %s in %s' % (tname, header))
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    from adopt_header import Layout
    ctx = ''.join(open(os.path.join(ROOT, 'include', 'game', f)).read() for f in sorted(os.listdir(os.path.join(ROOT, 'include', 'game'))) if f.endswith('.h') and os.path.join(ROOT, 'include', 'game', f) != os.path.abspath(header))
    lay = Layout(ctx + text)
    members, _, _ = lay.layout(tname)
    lines = m.group(1).split('\n')
    new, added = [], 0
    for line in lines:
        pm = re.match(r'^(\s*)char\s+(pad\w*)\s*\[([^\]]+)\];\s*$', line)
        mem = next((x for x in members if pm and x[0] == pm.group(2)), None)
        if not pm or not mem:
            new.append(line)
            continue
        ind, start = pm.group(1), mem[1]
        end = start + eval(pm.group(3), {}, {})
        cur = start
        for off in sorted(o for o in fields if start <= o and o + fields[o][0] <= end):
            if off < cur:
                continue
            if off > cur:
                new.append('%schar pad%X[0x%X];' % (ind, cur, off - cur))
            new.append('%s%s f%X;' % (ind, fields[off][1], off))
            added += 1
            cur = off + fields[off][0]
        if cur < end:
            new.append('%schar pad%X[0x%X];' % (ind, cur, end - cur))
    text = text[:m.start(1)] + '\n'.join(new) + text[m.end(1):]
    open(header, 'w').write(text)
    return added


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('prefix')
    ap.add_argument('--also', nargs='*', default=[])
    ap.add_argument('--fill')
    a = ap.parse_args()
    out = collect(a.prefix, set(a.also))
    if a.fill:
        print('%d fields added' % fill(a.fill, a.prefix, pick(out)))
        return
    for (off, size, kind), fs in sorted(out.items()):
        print('0x%04X %2d %s %3d %s' % (off, size, kind, len(fs), ' '.join(sorted(fs)[:4])))


if __name__ == '__main__':
    main()
