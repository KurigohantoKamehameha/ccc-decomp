#!/usr/bin/env python3
"""Compile the changed sources, and every source that includes a changed header, and compare with the original.

  python3 tools/verify_changed.py              changed since the last commit
  python3 tools/verify_changed.py --since REF  changed since REF
  python3 tools/verify_changed.py --all        everything that is not a library
  python3 tools/verify_changed.py FILE...      these too
"""
import argparse
import os
import re
import subprocess

import adopt_vectors
import guard
import lm
import lmrun
import matches
import module_headers
import readability

ROOT = matches.ROOT


def changed(ref):
    out = subprocess.check_output(['git', 'diff', '--name-only', ref], cwd=ROOT, text=True).split('\n')
    out += subprocess.check_output(['git', 'ls-files', '-o', '--exclude-standard', 'src', 'include'], cwd=ROOT, text=True).split('\n')
    return [p for p in out if p and os.path.exists(ROOT + '/' + p)]


def users(headers):
    """Sources that include one of the headers, directly or through another header."""
    incs = {}
    for d in ('include', 'src'):
        for at, _, fs in os.walk(os.path.join(ROOT, d)):
            for f in fs:
                p = os.path.join(at, f)
                incs[os.path.relpath(p, ROOT)] = {'include/' + x for x in re.findall(r'(?m)^#include "([\w/.]+)"', open(p).read())}
    want = set(headers)
    while True:
        more = {p for p, i in incs.items() if p not in want and i & want}
        if not more:
            return {p for p in want if p.startswith('src/')}
        want |= more


def check(job):
    path, flags = job
    name = os.path.splitext(os.path.basename(path))[0]
    text = open(ROOT + '/' + path).read()
    obj, log = lmrun.compile_src(lm.expand(text), flags, 'p')
    if not obj:
        m = re.search(r'error[^\n]*', log)
        return path, ['does not compile: ' + (m.group(0) if m else log[-200:])]
    return path, [n for n in matches.members(name) if not adopt_vectors.same(obj, n, text, data=True)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='*')
    ap.add_argument('--since', default='HEAD')
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    rows = matches.load()
    diff = changed(a.since)
    paths = set(diff) | set(a.files) | users([p for p in diff if p.startswith('include/')])
    if a.all:
        paths |= {p for p, r in rows.items() if readability.is_game(p, r[0])}
    paths = sorted(p for p in paths if p in rows)
    bad = 0
    for path, miss in module_headers.pool(check, [(p, matches.flagset(*rows[p][1:])) for p in paths], 4):
        for n in miss:
            bad += 1
            print('MISS', path, n[:200], flush=True)
    for p in paths:
        for x in guard.problems(os.path.join(ROOT, p)):
            bad += 1
            print('GUARD', x)
    print('%d files checked, %d problems' % (len(paths), bad))
    raise SystemExit(1 if bad else 0)


if __name__ == '__main__':
    main()
