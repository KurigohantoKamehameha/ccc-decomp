#!/usr/bin/env python3
"""Rename fields of a shared struct in its header and in every source that includes it.

Only accesses through variables, parameters and members declared as that type are renamed. Every changed
source is compiled; nothing is written unless all of them still match the original code.

  python3 tools/rename_field.py game/actor.h Actor f14=id f1C=flags
"""
import glob
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_types
import adopt_vectors
import matches
from adopt_header import Layout

ROOT = matches.ROOT


TEXT = {}


def read(path):
    if path not in TEXT:
        with open(os.path.join(ROOT, path)) as f:
            TEXT[path] = f.read()
    return TEXT[path]


def load_sources(paths):
    """The sources sit on a slow drive for some of us, so read them in parallel and only once."""
    with ThreadPoolExecutor(32) as ex:
        list(ex.map(read, paths))


def includers(header):
    heads = {'game/' + os.path.basename(p): read(p) for p in glob.glob(os.path.join(ROOT, 'include/game/*.h'))}
    hit = {header}
    while True:
        more = {h for h, t in heads.items() if h not in hit and any('"%s"' % x in t for x in hit)}
        if not more:
            break
        hit |= more
    rows = matches.load()
    load_sources(rows)
    return [p for p in sorted(rows) if any('"%s"' % h in read(p) for h in hit)], sorted(hit - {header})


def rename(text, tname, names, loose):
    view = re.search(r'struct (%sView) : %s \{\s(.*?)\};[ \t]*(?=\n)' % (tname, tname), text, re.S)
    if view:
        body = re.sub(r'(?<![\w.])(?<!->)(%s)\b' % '|'.join(map(re.escape, names)), lambda m: names[m.group(1)], view.group(2))
        text = text[:view.start(2)] + body + text[view.end(2):]
        text = rename_type(text, view.group(1), names, loose)
    return rename_type(text, tname, names, loose)


def rename_near(text, tname, names, shared):
    """Decide each access by the closest declaration of its base name above it."""
    decl = {}
    for m in re.finditer(r'\b(\w+)\s*(?:const\s*)?(?:[*&]+\s*(?:const\s+)?|\s)(\w+)\s*(?=[;,=)\[(])', text):
        if m.group(1) not in ('return', 'else', 'new', 'case', 'goto', 'delete'):
            decl.setdefault(m.group(2), []).append((m.start(), m.group(1)))

    def sub(m):
        near = [ty for at, ty in decl.get(m.group(1), []) if at < m.start()]
        owner = near[-1] if near else shared.get(m.group(1))
        if owner in (tname, tname + 'View'):
            return m.group(1) + m.group(2) + names[m.group(3)]
        return m.group(0)
    return re.sub(r'\b(\w+)((?:\[[^\]]*\])?\s*(?:->|\.)\s*)(%s)\b' % '|'.join(names), sub, text)


def rename_type(text, tname, names, loose):
    own = set(re.findall(r'\b%s\s*(?:const\s*)?[*&]+\s*(?:const\s+)?(\w+)' % tname, text)) | set(re.findall(r'\b%s\s+(\w+)\s*[;=\[]' % tname, text))
    for m in re.finditer(r'\b%s\s*\*[^;(){}]*;' % tname, text):
        own |= set(re.findall(r'\*\s*(\w+)', m.group(0)))
    known = set(re.findall(r'\b\w+\s*[*&]+\s*(\w+)\s*(?=[;,=)\[])', text))

    def sub(m):
        base = m.group(1)
        if base in own or (loose and base not in known):
            return base + m.group(2) + names[m.group(3)]
        return m.group(0)
    return re.sub(r'(\w*)((?:\[[^\]]*\]|\))?\s*(?:->|\.)\s*)(%s)\b' % '|'.join(names), sub, text)


def work(job):
    path, flags, texts = job
    name = os.path.splitext(os.path.basename(path))[0]
    why = ''
    for t in texts:
        ok, why = adopt_types.compare(name, t, flags)
        if ok:
            return path, t, ''
    return path, None, why


def main():
    header, tname = sys.argv[1:3]
    names = dict(a.split('=') for a in sys.argv[3:])
    hpath = os.path.join(ROOT, 'include', header)
    old = open(hpath).read()
    have = {f[0] for f in Layout(adopt_types.read_headers()).layout(tname)[0]}
    for a, b in names.items():
        if a not in have or b in have - set(names):
            sys.exit('bad rename %s=%s' % (a, b))
    a, b = Layout(old).bodies[tname][1:]
    body = re.sub(r'\b(%s)\b' % '|'.join(names), lambda m: names[m.group(1)], old[a:b])
    paths, heads = includers(header)
    rows = matches.load()
    jobs = []
    shared = {v: ty for ty, v in re.findall(r'extern\s+(?:struct\s+)?(\w+)\s*\**\s*(\w+)', old)}
    for p in paths:
        t = read(p)
        texts = list(dict.fromkeys([rename(t, tname, names, False), rename(t, tname, names, True), rename_near(t, tname, names, shared)]))
        jobs.append((p, matches.flagset(*rows[p][1:]), texts))
    print('%d sources; other headers that include it: %s' % (len(jobs), ' '.join(heads) or 'none'))
    open(hpath, 'w').write(rename(old[:a], tname, names, False) + body + rename(old[b:], tname, names, False))
    adopt_vectors.start()
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        res = list(ex.map(work, jobs, chunksize=4))
    bad = [(p, w) for p, t, w in res if t is None]
    if bad:
        open(hpath, 'w').write(old)
        for p, w in bad:
            print('FAIL', p, w)
        sys.exit(1)
    n = 0
    for p, t, _ in res:
        if t != read(p):
            n += 1
            open(os.path.join(ROOT, p), 'w').write(t)
    print('renamed in %d sources, all %d match' % (n, len(jobs)))


if __name__ == '__main__':
    main()
