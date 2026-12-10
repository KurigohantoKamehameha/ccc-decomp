#!/usr/bin/env python3
"""Side-by-side diff of one function: target asm against a candidate compiled with SNC.

usage: python3 tools/sdiff.py NAME FILE [C|CPP|XC] [--all]

FILE is a .c/.cpp source or a bt batch file (the first `//== NAME` section with the given flags is used,
first alternative of every <<<a|||b>>>). Flags default to the section's, else CPP for .cpp files, else C.
Differing lines are marked with *; --all prints every line, otherwise 3 lines of context around changes.
Needs the SNC environment (source the file CCC_SNCENV points to), like bt.py."""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)
os.environ.setdefault('WORK', os.path.join(os.environ.get('GCC_WORK', '/tmp'), 'sdiff'))

import bt
import lm
import lmrun


def pick(name, path, flags):
    text = open(path).read()
    if '//== ' not in text:
        fl = flags or ('CPP' if path.endswith('.cpp') else 'C')
        return text, fl
    parts = re.split(r'^//== (\S+)(?: (.*))?$', text, flags=re.M)
    common = parts[0]
    for i in range(1, len(parts), 3):
        n, fl, body = parts[i], (parts[i + 1] or '').strip() or 'C', parts[i + 2]
        if n == name and (flags is None or fl == flags):
            return bt.expand(common + body)[0], fl
    sys.exit('no section %s%s in %s' % (name, ' ' + flags if flags else '', path))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) < 2:
        sys.exit(__doc__)
    name, path = args[0], args[1]
    flags = args[2] if len(args) > 2 else None
    src, fl = pick(name, path, flags)
    if fl == 'C':
        opts = '-O2'
        src = re.sub(r'\b(D_[0-9A-F]{8})\[\]', r'\1[1]', src)
    else:
        opts = '-O2 -Xc=cp' if fl == 'XC' else '-O2 CPP'
        src = bt.wrap(src)
    want, vram, _ = lm.func_words(name)
    obj, log = lmrun.compile_src(lm.expand(src), opts, 'sd')
    if not obj:
        sys.exit(log)
    addrs = lm.sym_addrs()
    for n in set(re.findall(r'\b(?:D|func)_[0-9A-F]{8}\b', src)):
        addrs.setdefault(n, int(n[-8:], 16))
    got, err = lmrun.words_of(obj, name, addrs, vram)
    if err:
        sys.exit(err)
    ws, ms = got
    rows = []
    for i in range(max(len(want), len(ws))):
        a = want[i] if i < len(want) else None
        b = ws[i] if i < len(ws) else None
        m = ms[i] if i < len(ms) else 0xffffffff
        same = a is not None and b is not None and (a & m) == (b & m)
        da = lmrun.dis(a, vram + i * 4) if a is not None else '-'
        db = lmrun.dis(b, vram + i * 4) if b is not None else '-'
        rows.append((i * 4, same, da, db))
    ndiff = sum(not r[1] for r in rows)
    show = set(range(len(rows))) if '--all' in sys.argv else {
        j for k, r in enumerate(rows) if not r[1] for j in range(k - 3, k + 4)}
    last = -1
    for k, (off, same, da, db) in enumerate(rows):
        if k not in show:
            continue
        if last >= 0 and k != last + 1:
            print('   ...')
        print('%4x %s %-36s %s' % (off, ' ' if same else '*', da, db))
        last = k
    print('%s (%s): %d differing of %d (target %d)' % (name, fl, ndiff, len(rows), len(want)))


if __name__ == '__main__':
    main()
