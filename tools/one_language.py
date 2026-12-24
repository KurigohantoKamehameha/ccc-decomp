#!/usr/bin/env python3
"""Move sources to plain C++ (-O2 CPP) where they still give the original code.

A .c file becomes a .cpp file with its declarations and code in extern "C"; files in the old C++ dialect (-Xc=cp)
only change their flags. Casts that C++ wants are added. symbols/matches.tsv is updated.

  python3 tools/one_language.py [--range LO HI] [files...]
"""
import argparse
import multiprocessing as mp
import os
import re
from concurrent.futures import ProcessPoolExecutor

import adopt_decls
import adopt_types
import adopt_vectors
import lm
import lmrun
import matches
import readability

WANT = '-O2 CPP'
SNC = 'SNC 1.2.7503.0'


def wrap(text):
    if 'extern "C"' in text:
        return text
    lines = text.rstrip('\n').split('\n')
    last = max([i for i, l in enumerate(lines) if l.startswith('#include')], default=-1)
    head, body = lines[:last + 1], '\n'.join(lines[last + 1:]).strip('\n')
    return '\n'.join(head + ([''] if head else []) + ['extern "C" {', body, '}', ''])


def attempts(text, is_c):
    if is_c:
        text = wrap(text)
    yield text
    loose = re.sub(r'(?m)^((?:extern )?[\w \*]+\b\w+)\(\);$', r'\1(...);', text)
    if loose != text:
        yield loose


def work(job):
    path, flags = job
    full = os.path.join(matches.ROOT, path)
    name, ext = os.path.splitext(os.path.basename(path))
    why = ''
    for text in attempts(open(full).read(), ext == '.c'):
        for _ in range(6):
            ok, why = adopt_types.compare(name, text, WANT)
            if ok:
                new = path if ext == '.cpp' else path[:-2] + '.cpp'
                if new != path:
                    os.remove(full)
                open(os.path.join(matches.ROOT, new), 'w').write(text)
                return path, new, ''
            if not why.startswith('compile'):
                break
            fixed = adopt_decls.fix(text, lmrun.compile_src(lm.expand(text), WANT, 'p')[1])
            if fixed is None:
                break
            text = fixed
    return path, None, why


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--range', nargs=2, metavar=('LO', 'HI'), default=('0', 'FFFFFFFF'))
    a = ap.parse_args()
    lo, hi = (int(x, 16) for x in a.range)
    rows = matches.load()
    jobs = [(p, r[2]) for p, r in sorted(rows.items()) if readability.is_game(p, r[0]) and lo <= r[0] < hi
            and r[1] == SNC and r[2] != WANT and (not a.files or p in a.files)]
    adopt_vectors.start()
    good = 0
    with ProcessPoolExecutor(12, mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for path, new, why in ex.map(work, jobs, chunksize=4):
            if new is None:
                print('KEEP', path, rows[path][2], why)
                continue
            good += 1
            addr = rows.pop(path)[0]
            rows[new] = (addr, SNC, WANT)
    matches.save(rows)
    print('%d of %d files moved' % (good, len(jobs)))


if __name__ == '__main__':
    main()
