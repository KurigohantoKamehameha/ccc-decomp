#!/usr/bin/env python3
"""Count what still makes the game sources hard to read, per folder or file.

  alone     functions in a file of their own although the module has a joined file
  types     structs and unions a source defines for itself
  protos    game functions a source declares itself instead of including a header
  raw       raw offsets, decompiler names (var_, temp_, M2C_) and casts through int pointers
  unnamed   func_... and D_... names, and fields such as f1C
  short     one-letter names for pointers to game types
  long      lines over 120 characters

  python3 tools/readability.py                       per folder
  python3 tools/readability.py --by file 'battle/*'
"""
import argparse
import fnmatch
import re

import matches

COLS = {
    'types': r'(?m)^(?:typedef )?(?:struct|union|class)\b[^;()=]*\{',
    'protos': r'(?m)^(?:extern )?(?:"C" )?(?!return\b)[A-Za-z_][\w \*]*?[ \*][A-Z]\w*_\w+\([^{}=]*?\);',
    'raw': r'\((?:unsigned |signed )?(?:char|int|short) \*\)\s*[\w>&(-]+[^;,\n]{0,24}?\+ *(?:0x|\d)|M2C_|\bvar_(?!funcs)\w+|\btemp_\w+|\*\([\w ]+ \*+\)\(\(',
    'unnamed': r'\b(?:func|D)_[0-9A-F]{8}\b|(?:->|\.)f[0-9A-F]{1,4}\b(?!\()',
    'short': r'\b[A-Z]\w+ \*[a-z]\b(?= *[=;,)])',
    'long': r'(?m)^.{121,}$',
}
SKIP = ('/libs/', '/cri/', '/vfpu/', '/libc/', '/libgcc/', '/gu/')
LIBS = (0x0896DDD4, 0x0899EFF8)


def is_game(path, addr):
    return path.startswith('src/') and not any(s in path for s in SKIP) and not LIBS[0] <= addr < LIBS[1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('--by', choices=('folder', 'file'), default='folder')
    a = ap.parse_args()
    rx = {k: re.compile(v) for k, v in COLS.items()}
    out = {}
    for path, row in matches.load().items():
        name = path.split('/')[-1]
        if not is_game(path, row[0]) or a.names and not any(fnmatch.fnmatch(path[4:], g) for g in a.names):
            continue
        key = path[4:] if a.by == 'file' else path.split('/')[1]
        t = open(matches.ROOT + '/' + path).read()
        v = out.setdefault(key, [0] * (len(COLS) + 3))
        n = len(matches.every(row[0]))
        v[0] += 1
        v[1] += n
        v[2] += n == 1 and '_' in name
        for i, k in enumerate(COLS):
            v[i + 3] += len(rx[k].findall(t))
    wide = max(map(len, out), default=0) + 2
    print(a.by.ljust(wide) + ''.join('%8s' % c for c in ['files', 'funcs', 'alone'] + list(COLS)))
    total = [0] * (len(COLS) + 3)
    for key in sorted(out):
        total = [x + y for x, y in zip(total, out[key])]
        print(key.ljust(wide) + ''.join('%8d' % x for x in out[key]))
    print('total'.ljust(wide) + ''.join('%8d' % x for x in total))


if __name__ == '__main__':
    main()
