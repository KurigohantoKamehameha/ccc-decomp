#!/usr/bin/env python3
"""Replace local function declarations with a shared prototype header.

For each source that does not include HEADER: its single-line declarations of
functions that HEADER declares are removed and `#include "HEADER"` is added. The
caller verifies the changed files (tools/verify_changed.py) and reverts those that
no longer match (a local declaration with other types can change the callers' code).

  python3 tools/adopt_protos.py game/funcs.h [--dry] [--limit N] [files...]
"""
import argparse
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def declared(header_text):
    return set(re.findall(r'\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*;', header_text))


def adopt(path, header, names, dry):
    text = open(path).read()
    if '#include "%s"' % header in text:
        return 'has header'
    removed = []
    pat = re.compile(r'^[ \t]*(?:extern\s+(?:"C"\s+)?)?(?!return\b)[\w \t\*]*?\b(%s)\s*\([^;{}\n]*\)\s*;[ \t]*$'
                     % '|'.join(sorted(names, key=len, reverse=True)))
    out, depth, cblock = [], 0, []
    for line in text.split('\n'):
        top = depth == 0 or (depth == 1 and cblock and cblock[-1] == 1)
        m = pat.match(line) if top else None
        if m:
            removed.append(m.group(1))
        else:
            out.append(line)
        if re.match(r'\s*extern\s+"C"\s*\{', line):
            cblock.append(depth + 1)
        opens, closes = line.count('{'), line.count('}')
        depth += opens - closes
        while cblock and depth < cblock[-1]:
            cblock.pop()
    new = '\n'.join(out)
    if not removed:
        return 'no declarations'
    new = '#include "%s"\n' % header + new
    if not dry:
        open(path, 'w').write(new)
    return 'changed %d' % len(removed)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('header')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    names = declared(open(os.path.join(ROOT, 'include', a.header)).read())
    files = a.files or [os.path.join('src', f) for f in sorted(os.listdir(os.path.join(ROOT, 'src')))
                        if f.endswith(('.c', '.cpp'))]
    n = 0
    for f in files:
        r = adopt(os.path.join(ROOT, f), a.header, names, a.dry)
        print(f, r)
        if r.startswith('changed'):
            n += 1
            if a.limit and n >= a.limit:
                break


if __name__ == '__main__':
    main()
