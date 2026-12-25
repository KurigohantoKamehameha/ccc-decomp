#!/usr/bin/env python3
"""Replace functions or whole sources by new versions, but only those that still give the original code.

DRAFTS holds sections. "//== Actor_Reset" is followed by the new text of that function (and helpers that go
in front of it), "//== actor/Actor.cpp" by the complete new text of the file.
<<<a|||b>>> expands to variants; the first one that matches is written.

  python3 tools/rewrite.py DRAFTS
"""
import itertools
import multiprocessing as mp
import os
import re
import sys

import adopt_types
import adopt_vectors
import matches
import module_headers as mh

LIMIT = 400


def variants(text):
    parts = re.split(r'<<<(.*?)>>>', text, flags=re.S)
    choices = [p.split('|||') if i % 2 else [p] for i, p in enumerate(parts)]
    return [''.join(x) for x in itertools.islice(itertools.product(*choices), LIMIT)]


def in_file(path, name, text):
    """The file with the function called name replaced by text."""
    old = open(matches.ROOT + '/' + path).read()
    m = re.search(mh.HEAD % re.escape(name) + r'(?=\{)', old)
    _, end = mh.body_of(old, m.start())
    return old[:m.start()].rstrip('\n') + '\n\n' + text.strip('\n') + ('\n\n' + old[end:].lstrip('\n')).rstrip('\n') + '\n'


def work(job):
    name, path, flags, text = job
    new = text if '.' in name else in_file(path, name, text)
    ok, why = adopt_types.compare(path.split('/')[-1].rsplit('.', 1)[0], new, flags)
    return name, text, ok, why


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    rows, where = matches.load(), matches.functions()
    jobs, order = [], []
    for s in re.split(r'(?m)^//== ', open(sys.argv[1]).read())[1:]:
        name, text = s.split('\n', 1)
        name = name.strip()
        order.append(name)
        path = 'src/' + name if '.' in name else where[name]
        flags = matches.flagset(*rows[path][1:])
        jobs += [(name, path, flags, v) for v in variants(text.strip('\n') + '\n')]
    good, bad = {}, {}
    adopt_vectors.start()
    with mp.get_context('fork').Pool(int(os.environ.get('JOBS', 10)), initializer=adopt_vectors.start) as pool:
        for name, text, ok, why in pool.imap(work, jobs):
            if ok:
                good.setdefault(name, text)
            else:
                bad.setdefault(name, why)
    for name in order:
        if name in good:
            path = 'src/' + name if '.' in name else where[name]
            new = good[name] if '.' in name else in_file(path, name, good[name])
            open(matches.ROOT + '/' + path, 'w').write(new)
            print('OK  ', name)
        else:
            print('MISS', name, bad[name])


if __name__ == '__main__':
    main()
