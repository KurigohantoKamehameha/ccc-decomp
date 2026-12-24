#!/usr/bin/env python3
"""Check that every source using the given headers still compiles to the original code.

Includes sources that reach a header through another header, and every changed source.
Faster than verify_changed.py on large lists (about 30 s for 1200 files).

  python3 tools/verify_headers.py game/battle.h game/battle_funcs.h
"""
import multiprocessing as mp
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor

import adopt_vectors
import matches
import rename_field


def main():
    rows = matches.load()
    paths = set()
    args = sys.argv[1:]
    part, parts = 0, 1
    if args and args[0] == '--part':
        part, parts = map(int, args[1].split('/'))
        args = args[2:]
    for h in args:
        paths |= set(rename_field.includers(h)[0])
    out = subprocess.check_output(['git', 'status', '--porcelain', '--', 'src'], cwd=matches.ROOT, text=True)
    paths |= {l[3:].split(' -> ')[-1] for l in out.splitlines()}
    jobs = [(p, matches.flagset(*rows[p][1:]), [rename_field.read(p)]) for p in sorted(paths)[part::parts] if p in rows]
    adopt_vectors.start()
    with ProcessPoolExecutor(8, mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        bad = [(p, w) for p, t, w in ex.map(rename_field.work, jobs, chunksize=4) if t is None]
    for p, w in bad:
        print('MISS', p, w)
    print('%d / %d match' % (len(jobs) - len(bad), len(jobs)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
