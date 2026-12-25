#!/usr/bin/env python3
"""Replace private copies of small helper types (random numbers, colours, positions, method pointers) by one shared definition.

A private struct is tried when its data members have the types and alignment of a shared one; member names are renamed
by position. A source is only changed when it still compiles to the original code.

  python3 tools/share_types.py [--from 08804000] [--to 088BD700] [files...]
"""
import argparse
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_types
import adopt_vectors
import matches
import readability
import rename_private
from adopt_header import strip_methods

ROOT = matches.ROOT
SHARED = [('rng.h', 'Rng', 1), ('vec_copy.h', 'Pos2', 1), ('vec_copy.h', 'Pos2W', 1), ('vec_copy.h', 'Pos3', 1),
          ('vec_copy.h', 'Pos3W', 1), ('vec_copy.h', 'Vec3Copy', 1), ('vec_copy.h', 'Point2', 1), ('vec_copy.h', 'Size2', 1), ('types.h', 'Color', 0),
          ('state_prop.h', 'Pmf', 0), ('state_prop.h', 'MethodPtr', 0), ('file_ref.h', 'FileRef', 0), ('part_id.h', 'PartId', 0), ('vec.h', 'Vec2', 0),
          ('vec.h', 'Vec2A', 0), ('vec.h', 'Vec3A', 0), ('vec.h', 'Vec4A', 0), ('vec.h', 'Vec2WA', 0), ('vec.h', 'Vec3WA', 0)]
NAMES = {'Rng': None, 'Color': r'r|g|b|a|red|green|blue|alpha', 'Pmf': r'\w+', 'MethodPtr': r'off|offset|fn|f|d|i|idx|pfn|func', 'PartId': r'n|name|id', 'FileRef': r'data|size|flags|p|n',
         'Size2': r'w|h|width|height'}
DEF = re.compile(r'(?:\btypedef\s+)?\bstruct\b\s*((?:__attribute__\s*\(\(\s*aligned\s*\(\s*16\s*\)\s*\)\)\s*)?)(\w*)\s*\{')


def members(body):
    names, types = [], []
    for d in strip_methods(body).split(';'):
        d = ' '.join(d.split())
        m = re.match(r'((?:const |unsigned |signed |struct )*\w+)\s*(.*)$', d)
        if not m or not m[2]:
            continue
        for x in m[2].split(','):
            q = re.match(r'\s*(\**)\s*(\w+)\s*((?:\[\w+\])*)$', x)
            if not q:
                return None
            types.append((m[1] + q[1] + q[3]).replace('const ', '').replace('struct ', ''))
            names.append(q[2])
    return names, tuple(re.sub(r'^unsigned(?: int)?(?! char| short)', 'int', x) for x in types)


def fits(shared, names, body):
    if shared == 'Rng':
        return 'rand()' in body
    return all(re.fullmatch(NAMES.get(shared, r'x|y|z|w|q|pad\w*'), n) for n in names)


def structs(text):
    for m in DEF.finditer(text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        t = re.match(r'\s*((?:__attribute__\s*\(\(\s*aligned\s*\(\s*16\s*\)\s*\)\)\s*)?)(\w*)\s*;[ \t]*\n?', text[i:])
        if t and (m[2] or t[2]) and not (t[2] and 'typedef' not in m[0]):
            yield {n for n in (m[2], t[2]) if n}, text[m.end():i - 1], bool(m[1] or t[1]), (m.start(), i + t.end())


def table(wide):
    out = []
    if wide:
        seen = {}
        for h in sorted(os.listdir(os.path.join(ROOT, 'include/game'))):
            for tags, body, align, _ in structs(open(os.path.join(ROOT, 'include/game', h)).read()):
                m = members(body)
                if m and len(m[0]) >= 4 and len(set(m[1])) > 1 and not any(re.match(r'(char|unsigned char)\[', x) and n.startswith('pad') for n, x in zip(*m)):
                    seen.setdefault((m[1], align), []).append((h, sorted(tags)[-1], 0, *m, align))
        return [v[0] for v in seen.values() if len(v) == 1]
    for h, name, cpp in SHARED:
        text = open(os.path.join(ROOT, 'include/game', h)).read()
        for tags, body, align, _ in structs(text):
            if name in tags:
                out.append((h, name, cpp, *members(body), align))
                break
    return out


TABLE = table('--wide' in sys.argv)


def swap(text, tags, span, names, shared, header):
    new = text
    ren = {a: b for a, b in zip(names, shared[1]) if a != b}
    if ren:
        for t in tags:
            new, note = rename_private.rename(new, t, ren)
            if note and not note.startswith('no '):
                return None
    for t, body, align, (a, b) in structs(new):
        if t == tags:
            break
    else:
        return None
    new = new[:a] + new[b:]
    if shared[0] == 'Rng':
        new = re.sub(r'\bnext\(\)', 'Next()', new)
    for t in tags:
        if t == shared[0]:
            continue
        if re.search(r'\bstruct\s+%s\s*;' % t, new):
            new = re.sub(r'\bstruct\s+%s\s*;[ \t]*\n?' % t, '', new)
        new = re.sub(r'(?<![\w.>"])(?:struct\s+)?%s\b(?![^\n"]*\.h")' % t, shared[0], new)
    inc = '#include "game/%s"\n' % header
    if inc not in new:
        at = [m.end() for m in re.finditer(r'^#include .*\n', new, re.M) if new[:m.start()].count('{') == new[:m.start()].count('}')]
        p = at[-1] if at and at[-1] <= (new.find('{') if '{' in new else len(new)) else 0
        new = new[:p] + inc + new[p:]
    return new


def work(job):
    path, flags = job
    text = old = open(os.path.join(ROOT, path)).read()
    name = os.path.splitext(os.path.basename(path))[0]
    cpp, done, tried = path.endswith('.cpp') or 'CPP' in str(flags) or '-Xc' in str(flags), [], set()
    again = True
    while again:
        again = False
        for tags, body, align, span in list(structs(text)):
            m = members(body)
            if not m:
                continue
            for h, n, needs, names, types, al in TABLE:
                if types != m[1] or al != align or '--wide' not in sys.argv and not fits(n, m[0], body) or needs and not cpp or (tuple(sorted(tags)), n) in tried:
                    continue
                tried.add((tuple(sorted(tags)), n))
                if n not in tags and re.search(r'\bstruct\s+(?:__attribute__\S*\s+)?%s\s*[:{]|\}\s*%s\s*;' % (n, n), text):
                    continue
                if n not in tags and re.search(r'(?<![.>"/])\b%s\b(?!\.h)' % n, text) and 'game/' + h not in text:
                    continue
                new = swap(text, tags, span, m[0], (n, names), h)
                if new and adopt_types.compare(name, new, flags)[0]:
                    text = new
                    done.append('%s=%s' % ('/'.join(tags), n))
                    again = True
                    break
            if again:
                break
    return path, text if text != old else None, ' '.join(done)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--wide', action='store_true', help='try every struct of the shared headers with four or more members')
    ap.add_argument('--from', dest='lo', default='08804000')
    ap.add_argument('--to', dest='hi', default='089A67AC')
    a = ap.parse_args()
    rows = matches.load()
    files = a.files or [p for p, r in sorted(rows.items()) if readability.is_game(p, r[0]) and int(a.lo, 16) <= r[0] < int(a.hi, 16)]
    jobs = [(p, matches.flagset(*rows[p][1:])) for p in files if DEF.search(open(os.path.join(ROOT, p)).read())]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, t, why in ex.map(work, jobs, chunksize=2):
            if t:
                n += 1
                with open(os.path.join(ROOT, p), 'w') as f:
                    f.write(t)
                print('ok  ', p, why)
    print('%d of %d sources changed' % (n, len(jobs)))


if __name__ == '__main__':
    main()
