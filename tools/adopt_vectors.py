#!/usr/bin/env python3
"""Replace private vector and matrix structs with the shared ones from game/vec.h.

A struct is replaced when its members are exactly those of a shared type and its alignment is the
same. Every changed source is compiled with its own flags and kept only if the function is still
identical to the original; otherwise the types are tried one at a time.

  python3 tools/adopt_vectors.py [--from 08804000] [--to 088BD700] [--dry]
"""
import argparse
import multiprocessing as mp
import os
import re
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lm
import lmrun
import matches
import readability

SHAPES = {('fx', 'fy'): 'Vec2', ('fx', 'fy', 'fz'): 'Vec3', ('fx', 'fy', 'fz', 'fw'): 'Vec4',
          ('fx', 'fy', 'iz', 'iw'): 'Vec2W', ('fx', 'fy', 'fz', 'iw'): 'Vec3W',
          ('fm[16]',): 'Mat4', ('fm[4][4]',): 'Mat44'}
ALIGN = r'__attribute__\s*\(\(\s*aligned\s*\(\s*16\s*\)\s*\)\)'
DEF = re.compile(r'(?:^|(?<=;)|(?<=\{))[ \t]*(typedef\s+)?struct\s+(%s\s*)?(\w+\s*)?\{([^{}]*)\}\s*(%s\s*)?(\w+\s*)?;[ \t]*\n?' % (ALIGN, ALIGN), re.M)
INCLUDE = '#include "game/vec.h"\n'


def shape(body):
    out = []
    for part in body.split(';'):
        part = part.strip()
        if not part:
            continue
        m = re.match(r'(float|int)\s+(.*)$', part, re.S)
        if not m:
            return None
        out += [m.group(1)[0] + re.sub(r'\s+', '', n) for n in m.group(2).split(',')]
    return SHAPES.get(tuple(out))


def find(text):
    found = []
    for m in DEF.finditer(text):
        typedef, a1, tag, body, a2, name = m.groups()
        shared = shape(body)
        names = {n.strip() for n in (tag, name) if n}
        if not shared or not names or bool(typedef) != bool(name) or (typedef and '__attribute__' in names):
            continue
        found.append((m.group(0), names, shared + ('A' if a1 or a2 else '')))
    return found


def rewrite(text, defs):
    mapping = {}
    for block, names, shared in defs:
        for n in names:
            if mapping.setdefault(n, shared) != shared:
                return None
        text = text.replace(block, '', 1)
    for n, shared in mapping.items():
        if n != shared and re.search(r'(?:\.|->)\s*%s\b' % n, text):
            return None
    if any(t not in mapping and re.search(r'\b%s\b' % t, text) for t in mapping.values()):
        return None
    text = re.sub(r'\b(?:%s)\b' % '|'.join(map(re.escape, mapping)), lambda m: mapping[m.group(0)], text)
    if INCLUDE in text:
        return text
    incs = list(re.finditer(r'^#include .*\n', text, re.M))
    at = incs[-1].end() if incs else 0
    rest = text[at:].lstrip('\n')
    return text[:at] + INCLUDE + '\n' + rest


ADDRS = None


def start():
    lmrun.WORK = tempfile.mkdtemp(prefix='adopt_', dir='/dev/shm' if os.path.isdir('/dev/shm') else None)


def exact(name, text, flags, data=False):
    """Does the source compile to the original? For a source with a whole module, name is the file's."""
    obj, _ = lmrun.compile_src(lm.expand(text), flags, 'p')
    return bool(obj) and all(same(obj, n, text, data) for n in matches.members(name))


def same(obj, name, text='', data=False):
    """Is function name in the compiled obj the same as the original? data: its jump tables and constants too."""
    global ADDRS
    if ADDRS is None:
        ADDRS = lm.sym_addrs()
    want, vram = lm.func_words(name)[:2]
    addrs = dict(ADDRS)
    for n in re.findall(r'\bD_[0-9A-F]{8}\b', text):
        addrs.setdefault(n, int(n[2:], 16))
    got, err = lmrun.words_of(obj, name, addrs, vram)
    if err:
        return False
    ws, ms = got
    ok = len(ws) == len(want) and all((a ^ b) & m == 0 for a, b, m in zip(ws, want, ms))
    return ok and not (data and lmrun.data_diffs(obj, name, want, vram, addrs))


def work(job):
    path, flags = job
    full = os.path.join(matches.ROOT, path)
    text = open(full).read()
    name = os.path.splitext(os.path.basename(path))[0]
    defs = find(text)
    if not defs:
        return path, 0, 0, None
    new = rewrite(text, defs)
    if new and exact(name, new, flags):
        return path, len(defs), len(defs), new
    kept = []
    for d in defs:
        new = rewrite(text, kept + [d])
        if new and exact(name, new, flags):
            kept.append(d)
    return path, len(kept), len(defs), rewrite(text, kept) if kept else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--from', dest='lo', default='08804000')
    ap.add_argument('--to', dest='hi', default='089A67AC')
    ap.add_argument('--dry', action='store_true')
    a = ap.parse_args()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    jobs = [(p, matches.flagset(c, o)) for p, (x, c, o) in sorted(matches.load().items())
            if readability.is_game(p, x) and lo <= x < hi]
    files = done = total = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=start) as ex:
        for path, kept, found, new in ex.map(work, jobs, chunksize=8):
            done += kept
            total += found
            if new:
                files += 1
                if not a.dry:
                    open(os.path.join(matches.ROOT, path), 'w').write(new)
            if kept < found:
                print('kept private:', path, '%d of %d' % (found - kept, found))
    print('%d of %d structs replaced in %d files' % (done, total, files))


if __name__ == '__main__':
    main()
