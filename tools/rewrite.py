#!/usr/bin/env python3
"""Replace whole sources by new versions, but only those that still give the original code.

DRAFTS holds sections that start with "//== Name.cpp" followed by the complete new text.
<<<a|||b>>> expands to variants; the first one that matches is written.

  python3 tools/rewrite.py DRAFTS
"""
import itertools
import multiprocessing as mp
import re
import sys

import adopt_types
import adopt_vectors
import matches

LIMIT = 400


def variants(text):
    parts = re.split(r'<<<(.*?)>>>', text, flags=re.S)
    choices = [p.split('|||') if i % 2 else [p] for i, p in enumerate(parts)]
    return [''.join(x) for x in itertools.islice(itertools.product(*choices), LIMIT)]


def work(job):
    name, flags, text = job
    ok, why = adopt_types.compare(name.rsplit('.', 1)[0], text, flags)
    return name, text, ok, why


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    rows = matches.load()
    jobs, order = [], []
    for s in re.split(r'(?m)^//== ', open(sys.argv[1]).read())[1:]:
        name, text = s.split('\n', 1)
        name = name.strip()
        order.append(name)
        flags = matches.flagset(*rows['src/' + name][1:])
        jobs += [(name, flags, v) for v in variants(text.strip('\n') + '\n')]
    good, bad = {}, {}
    adopt_vectors.start()
    with mp.get_context('fork').Pool(10, initializer=adopt_vectors.start) as pool:
        for name, text, ok, why in pool.imap(work, jobs):
            if ok:
                good.setdefault(name, text)
            else:
                bad.setdefault(name, why)
    for name in order:
        if name in good:
            open('%s/src/%s' % (matches.ROOT, name), 'w').write(good[name])
            print('OK  ', name)
        else:
            print('MISS', name, bad[name])


if __name__ == '__main__':
    main()
