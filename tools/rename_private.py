#!/usr/bin/env python3
"""Rename fields of one private struct in one source file, and nothing else in that file.

The list has one struct per line: SOURCE STRUCT fXX=name ... (SOURCE may be a pattern such as Shop_*.cpp). An access is renamed only when its base
is a variable, parameter or member declared with that struct type. When a name is declared
with several types, the closest declaration above the access decides. Files that stop matching are kept as they were.

  python3 tools/rename_private.py list.txt
"""
import collections
import fnmatch
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_types
import adopt_vectors
import matches

ROOT = matches.ROOT
WORDS = {'return', 'else', 'new', 'case', 'goto', 'delete', 'struct', 'const', 'typedef', 'extern', 'operator'}


def bodies(text, name):
    spans = []
    for m in re.finditer(r'\bstruct\s+(?:__attribute__\s*\(\(.*?\)\)\s*)?%s\b[^;{}()]*\{' % name, text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        spans.append((m.end(), i - 1))
    for m in re.finditer(r'\bstruct\b[^{};()]*\{([^{}]*)\}\s*%s\s*;' % name, text):
        spans.append(m.span(1))
    return spans


def methods(text, name):
    spans = []
    for m in re.finditer(r'\b%s::~?\w+\([^()]*\)[^;{}]*\{' % name, text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        spans.append((m.end(), i - 1))
    return spans


def declarations(text):
    decl = collections.defaultdict(list)
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*(?:const\s*)?((?:[*&]\s*)*)(?:const\s+)?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?=[;,=)(:])', text):
        if m[1] in WORDS or m[3] in WORDS or not (m[2] or re.search(r'\s', text[m.end(1):m.start(3)])):
            continue
        decl[m[3]].append((m.start(), m[1]))
        for x in re.finditer(r',\s*[*&]*\s*(\w+)\s*(?:\[[^\]]*\]\s*)*(?=[;,=])', text[m.end():text.find(';', m.end()) + 1] if text[m.end():m.end() + 1] == ',' else ''):
            decl[x[1]].append((m.start(), m[1]))
    return decl


def rename(text, name, names):
    spans = bodies(text, name)
    if not spans:
        return text, 'no struct %s' % name
    words = set(re.findall(r'\w+', ' '.join(text[a:b] for a, b in spans)))
    names = {a: b for a, b in names.items() if a in words}
    if not names:
        return text, 'no such fields in %s' % name
    if set(names.values()) & words:
        return text, '%s already has %s' % (name, ' '.join(set(names.values()) & words))
    kin = [name]
    for k in kin:
        kin += [m[1] for m in re.finditer(r'\bstruct\s+(?:__attribute__\s*\(\(.*?\)\)\s*)?(\w+)\s*:\s*(?:public\s+)?%s\b' % k, text) if m[1] not in kin]
    pick = '|'.join(names)
    decl = declarations(text)

    member = [m.span() for m in re.finditer(r'\bstruct\b[^{};()]*\{[^{}]*\}', re.sub(r'\)[^;{}()]*\{[^{}]*\}', lambda x: ')' + ';' * (len(x[0]) - 1), text))]
    owned = lambda at: any(a <= at < b for a, b in member)

    def access(m):
        inner = re.search(r'(?:->|\.)\s*$', text[max(0, m.start() - 4):m.start()]) is not None
        near = [t for at, t in decl.get(m[1], []) if at <= m.start() and (owned(at) if inner else at < m.start())]
        types = {t for at, t in decl.get(m[1], [])}
        owner = near[-1] if near else types.pop() if len(types) == 1 else None
        return m[1] + m[2] + names[m[3]] if owner in kin else m[0]

    edits = {}
    for m in re.finditer(r'(?<!\w)(\w+)(\s*(?:\[[^\]]*\]\s*)*\)*\s*(?:->|\.)\s*)(%s)\b' % pick, text):
        if access(m) != m[0]:
            edits[m.start(3)] = m[3]
    for m in re.finditer(r'\(\s*(?:struct\s+)?%s\s*\*\s*\)[^;,()]*(?:\([^()]*\))?[^;,()]*\)\s*->\s*(%s)\b' % (name, pick), text):
        edits[m.start(1)] = m[1]
    for a, b in [s for k in kin for s in bodies(text, k) + methods(text, k)]:
        for m in re.finditer(r'(?:(?<=this->)|(?<![\w.])(?<!->))(%s)\b' % pick, text[a:b]):
            edits[a + m.start()] = m[1]
    for at in sorted(edits, reverse=True):
        text = text[:at] + names[edits[at]] + text[at + len(edits[at]):]
    return text, ''


def work(job):
    path, flags, structs = job
    with open(os.path.join(ROOT, path)) as f:
        text = old = f.read()
    notes = []
    for name, names in structs:
        text, note = rename(text, name, names)
        notes += [note] if note and not note.startswith('no ') else []
    if text == old:
        return path, None, '; '.join(notes) or 'nothing to rename'
    ok, why = adopt_types.compare(os.path.splitext(os.path.basename(path))[0], text, flags)
    return path, text if ok else None, '; '.join(notes + ([] if ok else [str(why)[:300]]))


def main():
    rows = matches.load()
    jobs = collections.OrderedDict()
    for line in open(sys.argv[1]):
        p = line.split()
        if len(p) < 3 or p[0].startswith('#'):
            continue
        paths = [r for r in rows if fnmatch.fnmatch(r, 'src/' + p[0])]
        if not paths:
            print('unknown source', p[0])
        for path in paths:
            jobs.setdefault(path, []).append((p[1], dict(x.split('=') for x in p[2:])))
    jobs = [(p, matches.flagset(*rows[p][1:]), s) for p, s in jobs.items()]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, t, why in ex.map(work, jobs, chunksize=2):
            if t:
                n += 1
                with open(os.path.join(ROOT, p), 'w') as f:
                    f.write(t)
            if why and (t or why != 'nothing to rename' and not re.fullmatch(r'(no (struct|such fields in) \w+(; )?)+', why)):
                print('ok  ' if t else 'kept', p, why)
    print('%d of %d sources renamed' % (n, len(jobs)))


if __name__ == '__main__':
    main()
