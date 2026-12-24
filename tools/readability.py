#!/usr/bin/env python3
"""Count what still makes the game sources hard to read, per packet, module or file.

  types     structs and unions a source defines for itself
  protos    game functions a source declares itself instead of including a header
  raw       raw offsets, decompiler names (var_, temp_, M2C_) and casts through int pointers
  unnamed   func_... and D_... names, and fields such as f1C
  short     one-letter names for pointers to game types
  long      lines over 120 characters

  python3 tools/readability.py                     per packet of docs/READABILITY.md
  python3 tools/readability.py --by module [--range LO HI]
  python3 tools/readability.py --by file 'BattleUnit_*'
"""
import argparse
import fnmatch
import re

import matches

COLS = {
    'types': r'(?m)^(?:typedef )?(?:struct|union|class)\b[^;()=]*\{',
    'protos': r'(?m)^(?:extern )?(?:"C" )?(?!return\b)[A-Za-z_][\w \*]*?[ \*][A-Z]\w*_\w+\([^{}=]*?\);',
    'raw': r'\((?:unsigned |signed )?(?:char|int|short) \*\)\s*[\w>&(-]+[^;,\n]{0,24}?\+ *(?:0x|\d)|M2C_|\bvar_\w+|\btemp_\w+|\*\([\w ]+ \*+\)\(\(',
    'unnamed': r'\b(?:func|D)_[0-9A-F]{8}\b|(?:->|\.)f[0-9A-F]{1,4}\b(?!\()',
    'short': r'\b[A-Z]\w+ \*[a-z]\b(?= *[=;,)])',
    'long': r'(?m)^.{121,}$',
}
SKIP = ('/libs/', '/cri/', '/vfpu/')
LIBS = (0x0896DDD4, 0x0899EFF8)


def is_game(path, addr):
    return path.startswith('src/') and not any(s in path for s in SKIP) and not LIBS[0] <= addr < LIBS[1]


def packets():
    t = open(matches.ROOT + '/docs/READABILITY.md').read()
    return [(m[1], int(m[2], 16), int(m[3], 16)) for m in
            re.finditer(r'(?m)^\| (\w+) \| ([0-9A-F]{8})-([0-9A-F]{8}) \|', t)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('--by', choices=('packet', 'module', 'file'), default='packet')
    ap.add_argument('--range', nargs=2, metavar=('LO', 'HI'), default=('0', 'FFFFFFFF'))
    a = ap.parse_args()
    lo, hi = (int(x, 16) for x in a.range)
    parts = packets() if a.by == 'packet' else []
    rx = {k: re.compile(v) for k, v in COLS.items()}
    out, order = {}, {}
    for path, row in matches.load().items():
        name = path.split('/')[-1]
        if not is_game(path, row[0]) or not lo <= row[0] < hi:
            continue
        if a.names and not any(fnmatch.fnmatch(name, g) for g in a.names):
            continue
        key = name if a.by == 'file' else name.split('_')[0].split('.')[0]
        if a.by == 'packet':
            key = next((n for n, b, e in parts if b <= row[0] < e), 'none')
        t = open(matches.ROOT + '/' + path).read()
        v = out.setdefault(key, [0] * (len(COLS) + 1))
        order[key] = min(order.get(key, row[0]), row[0])
        v[0] += 1
        for i, k in enumerate(COLS):
            v[i + 1] += len(rx[k].findall(t))
    print('%-26s' % a.by + ''.join('%8s' % c for c in ['files'] + list(COLS)))
    total = [0] * (len(COLS) + 1)
    for key in sorted(out, key=lambda k: order[k]):
        total = [x + y for x, y in zip(total, out[key])]
        print('%-26s' % key + ''.join('%8d' % x for x in out[key]))
    print('%-26s' % 'total' + ''.join('%8d' % x for x in total))


if __name__ == '__main__':
    main()
