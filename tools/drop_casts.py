#!/usr/bin/env python3
"""Drop pointer casts that say nothing: the source still compiles and the functions still match without them.

  python3 tools/drop_casts.py File.cpp ...
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tweak

CAST = re.compile(r'\((?:const |unsigned |signed |struct )*\w+(?: const)? ?\*+(?: const)?\)(?=[&(*\w"])|\(int\)(?=\(\((?:char|void|int) \*\)|\((?:char|void|const char) \*\))')


def without(text, spots):
    for a, b in reversed(spots):
        text = text[:a] + text[b:]
    return text


def casts(text):
    """Places of the casts in code, not of parameter lists such as `f(Type *)`."""
    out = []
    for m in CAST.finditer(text):
        before = text[max(0, m.start() - 200):m.start()]
        line = before[before.rfind('\n') + 1:]
        if re.search(r'\w$|^\s*//|^#', line) and not re.search(r'\b(return|else)$', line):
            continue
        out.append(m.span())
    return out


def work(job):
    path, flags = job
    text = open(path).read()
    total = 0
    for _ in range(3):
        spots = casts(text)
        for _ in range(30):
            new = without(text, spots)
            obj, log = tweak.compile_text(new, flags)
            if obj or not spots:
                break
            bad = {e[0] for e in tweak.errors(new, log)}
            line = lambda at: text.count('\n', 0, at) + 1
            left = [s for s in spots if line(s[0]) not in bad]
            if len(left) == len(spots):
                bad = {b + d for b in bad for d in (-2, -1, 1, 2)}
                left = [s for s in spots if line(s[0]) not in bad]
            if len(left) == len(spots):
                near = {max((s[0] for s in spots if line(s[0]) <= b), default=0) for b in bad}
                left = [s for s in spots if s[0] not in near]
            if len(left) == len(spots):
                return path, total, 'errors not understood'
            spots = left
        budget = [60]

        def keep(text, spots):
            """(text, number dropped), halving until each half matches."""
            if not spots or budget[0] <= 0:
                return text, 0
            budget[0] -= 1
            new = without(text, spots)
            if tweak.good(path, new, flags):
                return new, len(spots)
            if len(spots) == 1:
                return text, 0
            k = len(spots) // 2
            text, b = keep(text, spots[k:])
            text, a = keep(text, spots[:k])
            return text, a + b

        text, n = keep(text, spots)
        total += n
        if not n:
            break
    if total:
        text = re.sub(r'(?<![\w)])\((&?[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*)\)(?=[,;)])', r'\1', text) if tweak.good(path, re.sub(r'(?<![\w)])\((&?[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*)\)(?=[,;)])', r'\1', text), flags) else text
        open(path, 'w').write(text)
    return path, total, ''


def main():
    jobs = tweak.files(sys.argv[1:])
    for path, n, why in tweak.pool(work, jobs):
        if n or why:
            print('%s: %d casts dropped %s' % (path, n, why), flush=True)


if __name__ == '__main__':
    main()
