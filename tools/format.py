#!/usr/bin/env python3
"""Format sources with clang-format and the repo's .clang-format; write only exact matches.

Needs clang-format (pip install clang-format).

  python3 tools/format.py 'src/battle/*'            files by glob
  python3 tools/format.py --range 0x08804000 0x08850000
  python3 tools/format.py --check 'src/actor/*'     only report what is not formatted
"""
import os
import argparse
import glob
import multiprocessing as mp
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor

import adopt_types
import adopt_vectors
import matches
import readability


def work(job):
    path, flags, check = job
    full = matches.ROOT + '/' + path
    src = open(full).read()
    r = subprocess.run(['clang-format', '--style=file', full], capture_output=True, text=True)
    if r.returncode:
        return path, 'error', r.stderr[:100]
    if r.stdout == src:
        return path, 'same', ''
    if check:
        return path, 'open', ''
    ok, why = adopt_types.compare(path.split('/')[-1].split('.')[0], r.stdout, flags)
    if ok:
        open(full, 'w').write(r.stdout)
    return path, 'done' if ok else 'miss', why


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--range', nargs=2, metavar=('LO', 'HI'))
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    rows = matches.load()
    want = set()
    for g in a.files:
        want |= {p[len(matches.ROOT) + 1:] for p in glob.glob(matches.ROOT + '/' + g)}
    if a.range:
        lo, hi = (int(x, 16) for x in a.range)
        want |= {p for p, r in rows.items() if lo <= r[0] < hi}
    jobs = [(p, matches.flagset(*rows[p][1:]), a.check) for p in sorted(want)
            if p in rows and readability.is_game(p, rows[p][0])]
    adopt_vectors.start()
    count = {}
    with ProcessPoolExecutor(int(os.environ.get('JOBS', 8)), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for path, state, why in ex.map(work, jobs, chunksize=4):
            count[state] = count.get(state, 0) + 1
            if state in ('miss', 'error', 'open'):
                print(state.upper(), path, why)
    print(', '.join('%d %s' % (n, s) for s, n in sorted(count.items())) or 'no files')
    sys.exit(1 if set(count) & {'miss', 'error', 'open'} else 0)


if __name__ == '__main__':
    main()
