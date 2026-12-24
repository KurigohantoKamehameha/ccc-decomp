#!/usr/bin/env python3
"""Move sources that declare a shared global with a private struct onto the shared header.

Every global of the header is handled in one go, because including the header declares them all. Field accesses are
matched by offset; a field with another type is reached through a cast. A source is only changed when it still
compiles to the original code.

  python3 tools/adopt_globals.py game/save.h g_Save=Save g_GameState=GameState -- files...
"""
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import adopt_types
import adopt_vectors
import matches
from adopt_header import Layout, struct_bodies


def tree(lay, name, base=0, path=''):
    """Every reachable field as (offset, size, dims, kind, path), containers first."""
    for f, off, s, kind, dims in lay.layout(name)[0]:
        yield base + off, s, dims, kind, path + f
        if kind[0] == 'struct' and not dims:
            yield from tree(lay, kind[1], base + off, path + f + '.')


def ctype(kind):
    return 'void *' if kind[0] == 'p' else kind[1]


def drop_struct(text, name):
    m = re.search(r'(?:typedef\s+)?struct\s+(?:__attribute__\(\(\w+\(\d+\)\)\)\s*)?(\w*)\s*(?=\{)', text)
    for m in re.finditer(r'(typedef\s+)?struct\s*(?:__attribute__\(\([^{;]*?\)\)\s*)?(\w*)\s*\{', text):
        depth, i = 1, m.end()
        while depth:
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        tail = re.match(r'\s*(\w*)\s*;[ \t]*\n?', text[i:])
        if tail and name in (m.group(2), tail.group(1)):
            return text[:m.start()] + text[i + tail.end():]
    return text


def convert(text, header, globs, cpp):
    inc = '#include "%s"\n' % header
    if inc in text:
        return None, 'has header'
    heads = adopt_types.read_headers()
    shared = Layout(heads)
    own = struct_bodies(text)
    htext = open(os.path.join(ROOT, 'include', header)).read()
    found, keep = 0, ''
    for g, tname in globs.items():
        d = re.search(r'(?:extern\s+"C"\s+)?extern\s+(?:struct\s+)?((?:unsigned\s+)?\w+)\s*(\**)\s*%s\s*(\[\w*\])?\s*;[ \t]*\n?|extern\s+"C"\s+(?:struct\s+)?((?:unsigned\s+)?\w+)\s*(\**)\s*%s\s*(\[\w*\])?\s*;[ \t]*\n?' % (g, g), text)
        if not d:
            if re.search(r'\b%s\b' % g, text):
                return None, 'declaration of ' + g
            continue
        p, stars, arr = d.group(1) or d.group(4), d.group(2) or d.group(5), d.group(3) or d.group(6)
        text = text[:d.start()] + '\n' * d.group(0).count('\n') * 0 + text[d.end():]
        if p not in own:
            t = p + ' ' + (stars or '')
            text = re.sub(r'&\s*%s\b' % g, '((%s*)&%s)' % (t, '\0'), text)
            text = re.sub(r'\b%s\b' % g, ('((%s *)&\0)' if arr else '(*(%s*)&\0)') % t, text)
            text = text.replace('\0', g)
            continue
        found += 1
        if not re.search(r'extern[^;]*\b%s\b' % g, htext):
            keep += 'extern %s%s %s%s;\n' % ('"C" ' if cpp else '', tname, stars or '', g)
        lay = Layout(heads + '\n' + text)
        try:
            mine = {f: (off, s, dims, kind) for f, off, s, kind, dims in lay.layout(p)[0]}
        except (KeyError, AttributeError) as e:
            return None, '%s: %s' % (p, e)
        spots = {}
        for off, s, dims, kind, path in tree(shared, tname):
            spots.setdefault(off, []).append((s, dims, kind, path))
        names = {g} | set(re.findall(r'\b%s\s*[*&]+\s*(?:const\s+)?(\w+)' % p, text)) | set(re.findall(r'\b%s\s+(\w+)\s*[;=]' % p, text))
        miss = []

        def sub(m):
            f = m.group(3)
            if f not in mine:
                return m.group(0)
            off, s, dims, kind = mine[f]
            best = None
            for ss, sd, sk, path in spots.get(off, []):
                same = ss == s and sd == dims and sk == kind
                if same:
                    return m.group(1) + m.group(2) + path
                if best is None or (ss == s and not sd):
                    best = path
            if best is None:
                miss.append('%s+%X' % (tname, off))
                return m.group(0)
            t = ctype(kind)
            lead = m.group(1) + m.group(2) + best
            return '((%s *)&%s)' % (t, lead) if dims else '(*(%s *)&%s)' % (t, lead)

        text = re.sub(r'(?<![\w.>])(%s)(\s*(?:\.|->)\s*)(\w+)\b' % '|'.join(map(re.escape, names)), sub, text)
        if miss:
            return None, 'no field ' + ' '.join(sorted(set(miss)))
        text = drop_struct(text, p)
        if p != tname:
            text = re.sub(r'\b(?:struct\s+)?%s\b' % p, tname, text)
        own = struct_bodies(text)
    if not found:
        return None, 'no private struct'
    for t in struct_bodies(htext):
        if t in own:
            text = re.sub(r'\b%s\b' % t, 'Local' + t, text) if t not in globs.values() else text
    text = re.sub(r'extern "C" \{\s*\}\n?', '', text)
    head = re.match(r'(?:\s*#include[^\n]*\n)*', text)
    return text[:head.end()] + inc + keep + text[head.end():], ''


def work(job):
    path, flags, header, globs = job
    try:
        old = open(os.path.join(ROOT, path)).read()
        text, why = convert(old, header, globs, path.endswith('pp'))
        if text:
            ok, why = adopt_types.compare(os.path.splitext(os.path.basename(path))[0], text, flags)
            if ok:
                return path, text, ''
    except Exception as e:
        why = '%s %s' % (type(e).__name__, e)
    return path, None, why


def main():
    cut = sys.argv.index('--')
    header, globs, files = sys.argv[1], dict(a.split('=') for a in sys.argv[2:cut]), sys.argv[cut + 1:]
    rows = matches.load()
    adopt_vectors.start()
    jobs = [(f, matches.flagset(*rows[f][1:]), header, globs) for f in files]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, t, why in ex.map(work, jobs, chunksize=2):
            if t:
                n += 1
                open(os.path.join(ROOT, p), 'w').write(t)
            else:
                print(p, why)
    print('%d of %d changed' % (n, len(jobs)))


if __name__ == '__main__':
    main()
