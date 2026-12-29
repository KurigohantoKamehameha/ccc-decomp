#!/usr/bin/env python3
"""Try new versions of single functions; every function is judged alone, so one that misses does not hide the others.

DRAFTS holds sections. "//== Actor_Reset" is followed by the new text of that function (with helpers that go in front of
it), "//== actor/Actor.cpp" by the complete new text of the file, which is written first, whatever still misses in it.
{{name:a|b|c}} (or a|||b for code with ||) tries each choice, and {{name}} repeats the choice made. The matching variants are written when every section
has one; otherwise the closest one is shown as a diff.

  python3 tools/tryfn.py DRAFTS [--diff 30] [--keep]     --keep also writes the closest variant
"""
import argparse
import difflib
import itertools
import multiprocessing as mp
import os
import re
import sys

import adopt_vectors
import insdiff
import lm
import lmrun
import matches
import module_headers as mh

LIMIT = 600


def expand(text):
    choices = {}
    for n, c in re.findall(r'\{\{(\w+):(.*?)\}\}(?!\})', text, re.S):
        choices.setdefault(n, c.split('|||') if '|||' in c else re.split(r'(?<!\|)\|(?!\|)', c))
    for combo in itertools.islice(itertools.product(*choices.values()), LIMIT):
        d = dict(zip(choices, combo))
        yield re.sub(r'\{\{(\w+)(?::.*?\}\}(?!\})|\}\})', lambda m: d[m[1]], text, flags=re.S)


def replaced(old, name, text):
    """old with the function called name replaced by text; helpers that text brings replace those of the same name."""
    for helper in re.findall(r'(?m)^(?:(?:static )?inline|FORCE_INLINE) [^;{}()]*?(\w+)\([^;{}]*\)\n?\{', text):
        m = re.search(mh.HEAD % re.escape(helper) + r'(?=\{)', old)
        if m:
            old = old[:m.start()].rstrip('\n') + '\n\n' + old[mh.body_of(old, m.start())[1]:].lstrip('\n')
    m = re.search(mh.HEAD % re.escape(name) + r'(?=\{)', old)
    if not m:
        sys.exit('no definition of ' + name)
    _, end = mh.body_of(old, m.start())
    return old[:m.start()].rstrip('\n') + '\n\n' + text.strip('\n') + ('\n\n' + old[end:].lstrip('\n')).rstrip('\n') + '\n'


def lines(words, vram):
    return [insdiff.clean(lmrun.dis(w, vram + 4 * i)) for i, w in enumerate(words)]


def work(job):
    name, flags, new = job
    obj, log = lmrun.compile_src(lm.expand(new), flags, 'p')
    if not obj:
        e = re.search(r'[^\n]*error[^\n]*(?:\n[^\n]*){0,2}', log)
        return 1 << 20, e.group(0)[-300:] if e else log[-300:]
    if adopt_vectors.same(obj, name, new, data=True):
        return 0, ''
    want, vram = lm.func_words(name)[:2]
    addrs = dict(adopt_vectors.ADDRS)
    for n in re.findall(r'\bD_[0-9A-F]{8}\b', new):
        addrs.setdefault(n, int(n[2:], 16))
    got, err = lmrun.words_of(obj, name, addrs, vram)
    if err:
        return 1 << 19, str(err)[:160]
    ws, ms = got
    ours = [w if i >= len(want) or (w ^ want[i]) & ms[i] else want[i] for i, w in enumerate(ws)]
    a, b = lines(want, vram), lines(ours, vram)
    out, n = [], 0
    for tag, i, j, k, q in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != 'equal':
            n += max(j - i, q - k)
            out += ['-- %x' % (i * 4)] + ['     ' + x for x in a[max(0, i - 2):i]]
            out += ['  T  ' + x for x in a[i:j]] + ['  O  ' + x for x in b[k:q]] + ['     ' + x for x in a[j:j + 1]]
    if not out:
        out = ['  %x  T %s | O %s' % (i * 4, lmrun.dis(w, vram + 4 * i), lmrun.dis(o, vram + 4 * i))
               for i, (w, o) in enumerate(zip(want, ours)) if w != o]
    return max(n, 1), '\n'.join(out) or 'only data differs'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('drafts')
    ap.add_argument('--diff', type=int, default=30)
    ap.add_argument('--keep', action='store_true')
    a = ap.parse_args()
    adopt_vectors.start()
    rows, where = matches.load(), matches.functions()
    adopt_vectors.ADDRS = lm.sym_addrs()
    todo = []
    for s in re.split(r'(?m)^//== ', open(a.drafts).read())[1:]:
        name, text = s.split('\n', 1)
        name = name.strip()
        if '.' in name:
            open(matches.ROOT + '/src/' + name, 'w').write(text.strip('\n') + '\n')
            todo += [(n, 'src/' + name, None) for n in matches.members(name.split('/')[-1].rsplit('.', 1)[0])]
        else:
            todo.append((name, where[name], text))
    left = 0
    # The first variant of every section goes in before any of them is judged: they may need each other.
    texts, first = {}, {}
    for name, path, text in todo:
        old = texts.setdefault(path, open(matches.ROOT + '/' + path).read())
        if text is not None:
            first[name] = next(expand(text))
            texts[path] = replaced(old, name, first[name])
    before = dict(texts)
    with mp.get_context('fork').Pool(int(os.environ.get('JOBS', 10)), initializer=adopt_vectors.start) as pool:
        for name, path, text in todo:
            vs = [''] if text is None else list(expand(text))
            flags = matches.flagset(*rows[path][1:])
            news = [before[path] if text is None else replaced(before[path], name, v) for v in vs]
            best = None
            for v, (n, why) in zip(vs, pool.imap(work, [(name, flags, x) for x in news], chunksize=1)):
                if best is None or n < best[0]:
                    best = n, why, v
                if n == 0:
                    break
            if text is not None:
                keep = best[0] == 0 or a.keep
                new = best[2] if keep else first[name]
                texts[path] = replaced(texts[path], name, new)
            if best[0] == 1 << 20:
                sys.exit(path + ' does not compile, nothing written: ' + best[1])
            if best[0]:
                left += 1
                print('MISS %s: %s of %d variants' % (name, best[0] if best[0] < 1 << 19 else 'none', len(vs)))
                print('\n'.join(best[1].split('\n')[:a.diff]))
            elif text is not None:
                print('OK  ', name)
    if left == 0 or a.keep:
        for path, text in texts.items():
            open(matches.ROOT + '/' + path, 'w').write(text)
    else:
        print('nothing written; --keep writes the closest variants')
    print(left, 'left')


if __name__ == '__main__':
    main()
