#!/usr/bin/env python3
"""Give private struct copies the field names of the shared struct they are a copy of.

For functions whose match needs a private struct: when the first parameter (or a declared global such as g_Shop) points
to a struct defined in the file, and the module's shared struct is known, unnamed fields (f1C) take the shared name of the
same offset and size. A file is written only when it still compiles to the original code.

  python3 tools/name_copies.py [--dry] files...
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
import raw_fields
from adopt_header import Layout

GLOBALS = {}
ALIASES = {'Unit': 'BattleUnit', 'U': 'BattleUnit', 'Un': 'BattleUnit', 'Side': 'BattleSide', 'Cam': 'GameCamera', 'CamN': 'GameCamera', 'Surf': 'Surface',
           'Act': 'Actor', 'A': 'Actor', 'Act2': 'Actor', 'Para': 'ActorParams', 'Btl': 'Battle', 'Bat': 'Battle', 'Bt': 'Battle', 'B': 'Battle', 'Hud': 'BattleHud',
           'Bh': 'BattleHud', 'Mdl': 'Model', 'Lay': 'Layout', 'Sv': 'Save', 'Gs': 'GameState', 'Cd': 'CharacterData'}


def globals_():
    for d, _, fs in os.walk(os.path.join(ROOT, 'include', 'game')):
        for f in fs:
            for m in re.finditer(r'^\s*extern\s+(?:struct\s+)?([A-Z]\w+)\s*(\*?)\s*(g_\w+);', open(os.path.join(d, f)).read(), re.M):
                GLOBALS[m.group(3)] = (m.group(1), m.group(2))


def copies(text, name):
    """(private struct, shared struct) pairs."""
    m = raw_fields.first(text, name)
    t = raw_fields.TYPES.get(name.split('_')[0])
    if m and t and m.group(1) != t:
        yield m.group(1).replace('struct ', ''), t, 1
    for m in re.finditer(r'extern\s+(?:struct\s+)?([A-Z]\w*)\s*(\*?)\s*(g_\w+);', text):
        g = GLOBALS.get(m.group(3))
        if g and g[0] != m.group(1) and g[1] == m.group(2):
            yield m.group(1), g[0], 1
    for a in set(re.findall(r'\bstruct\s+(?:__attribute__\S*\s+)?(\w+)', text)) & set(ALIASES):
        yield a, ALIASES[a], 0


def rename(text, name):
    ren, clash = {}, 0
    shared = Layout(CTX['h'])
    own = Layout(text)
    for a, t, sure in copies(text, name):
        if t not in shared.bodies or a not in own.bodies or a in shared.bodies:
            continue
        try:
            mine, theirs = own.layout(a)[0], shared.layout(t)[0]
        except (KeyError, ValueError):
            continue
        at = {o: (f, s, k, d) for f, o, s, k, d in theirs}
        good = bad = 0
        found = {}
        for f, o, s, k, d in mine:
            if f.startswith('pad') or o not in at:
                bad += not f.startswith('pad') and not any(o2 <= o < o2 + s2 * max(1, len(d2) and d2[0] or 1) for o2, (f2, s2, k2, d2) in at.items())
                continue
            f2, s2, k2, d2 = at[o]
            if s != s2 and not (d or d2):
                bad += 1
                continue
            good += 1
            if re.match(r'f[0-9A-F]+$', f) and int(f[1:], 16) == o and not re.match(r'(?:f[0-9A-F]+|pad\w*)$', f2):
                found[f] = f2
        if bad * 3 > good or not good or not sure and (bad or good < 2):
            clash += 1
            continue
        for f, n in found.items():
            if len(re.findall(r'(?<![>.])\b%s\b(?=\s*(?:\[\w*\])*\s*[;,])(?=[^()]*;)' % f, ''.join(b for b, *_ in [x if isinstance(x, tuple) else (x,) for x in own.bodies.values()] if isinstance(b, str)))) == 1 \
                    and not re.search(r'\b%s\b' % n, text) and ren.get(f, n) == n:
                ren[f] = n
    if not ren:
        return None, 'nothing' if not clash else 'layout does not fit'
    return re.sub(r'\b(%s)\b' % '|'.join(ren), lambda m: ren[m.group(1)], text), ren


CTX = {}


def work(job):
    path, flags = job
    old = open(os.path.join(ROOT, path)).read()
    name = os.path.splitext(os.path.basename(path))[0]
    try:
        new, ren = rename(old, name)
    except (ValueError, KeyError, IndexError, AttributeError, TypeError) as e:
        return path, None, '%s %s' % (type(e).__name__, e)
    if not new:
        return path, None, ren
    ok, why = adopt_types.compare(name, new, flags)
    return path, new if ok else None, ren if ok else why


def main():
    args = [a for a in sys.argv[1:] if a != '--dry']
    rows = matches.load()
    CTX['h'] = adopt_types.read_headers()
    raw_fields.collect(rows)
    globals_()
    jobs = [(f, matches.flagset(*rows[f][1:])) for f in args]
    n = k = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, v, why in ex.map(work, jobs, chunksize=4):
            if v:
                n += 1
                k += len(why)
                if '--dry' not in sys.argv:
                    open(os.path.join(ROOT, p), 'w').write(v)
                print('ok', p, ' '.join('%s=%s' % x for x in why.items()))
            else:
                print('kept', p, str(why)[:120])
    print('%d fields named in %d of %d files' % (k, n, len(jobs)))


if __name__ == '__main__':
    main()
