#!/usr/bin/env python3
"""Declare every global that several game sources use once, with one type, in include/game/<module>_globals.h.

  scan    choose type and module of each shared global from the declarations in the sources
  write   write the headers
  adopt   make the sources include them instead of declaring the globals; writes only exact matches

  python3 tools/module_globals.py scan write
  python3 tools/module_globals.py adopt [--files REGEX]

Strings (s_...), state methods and vtables stay where they are used. symbols/globals.tsv holds types and
modules chosen by hand (NAME<tab>TYPE<tab>MODULE, either may be empty); they win over the votes.
"""
import argparse
import collections
import itertools
import json
import os
import re

import adopt_globals
import adopt_types
import matches
import module_headers as M
import readability
from adopt_header import Layout, struct_bodies

ROOT = matches.ROOT
STATE = ROOT + '/build/module_globals.json'
HANDS = ROOT + '/symbols/globals.tsv'
QUAL = r'(?:const |unsigned |signed |struct |union )*'
DECL = re.compile(r'(?m)^([ \t]*)(extern\s+(?:"C"\s+)?)(%s\w+)\b([^;(){}=]+);[ \t]*\n?' % QUAL)
PART = re.compile(r'\s*((?:\*|const\b|\s)*)([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(__attribute__.*)?$', re.S)
PRIM = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'unsigned', 'bool'}

TYPES = {}


def parts(rest):
    return [PART.match(p) for p in re.split(r',(?![^\[]*\])', rest)]


def clean(t):
    t = re.sub(r'\b(?:struct|union) ', '', t)
    t = re.sub(r'\bunsigned\b(?! (?:int|char|short|long))', 'unsigned int', t)
    return re.sub(r'\s+', ' ', t).strip()


def declared(text):
    """name -> (type before the name, dimensions)"""
    out = {}
    for m in DECL.finditer(text):
        for q in parts(m[4]):
            if q:
                out[q[2]] = clean(m[3]) + ' ' + re.sub(r'\s+', '', q[1]), q[3]
    return {n: (t.strip(), d) for n, (t, d) in out.items()}


def drop(text, names):
    def sub(m):
        keep = [p for p, q in zip(re.split(r',(?![^\[]*\])', m[4]), parts(m[4])) if not q or q[2] not in names]
        if len(keep) == len(parts(m[4])):
            return m[0]
        return m[1] + m[2] + m[3] + ','.join(keep) + ';\n' if keep else ''
    return DECL.sub(sub, text)


def known_types():
    ctx = adopt_types.read_headers()
    names = {}
    for h in sorted(os.listdir(M.INC)):
        if h.endswith('.h') and not h.endswith(('_funcs.h', '_globals.h')):
            for n in struct_bodies(open(M.INC + h).read()):
                names.setdefault(n, h)
            for n in re.findall(r'(?m)^\} (\w+);', open(M.INC + h).read()):
                names.setdefault(n, h)
    return names


def hands():
    out = {}
    if os.path.exists(HANDS):
        for line in open(HANDS):
            if line.strip() and not line.startswith('#'):
                n, t, m = (line.rstrip('\n').split('\t') + ['', ''])[:3]
                out[n] = t, m
    return out


def dims_of(ds):
    best = ''
    for d in ds:
        size = [int(x, 0) if re.fullmatch(r'\d+|0x[0-9A-Fa-f]+', x) else 0 for x in re.findall(r'\[([^\]]*)\]', d)]
        if d.count('[') > best.count('[') or d.count('[') == best.count('[') and size > \
                [int(x, 0) if re.fullmatch(r'\d+|0x[0-9A-Fa-f]+', x) else 0 for x in re.findall(r'\[([^\]]*)\]', best)]:
            best = d
    return re.sub(r'^\[1?\]', '[]', best)


def scan():
    rows = matches.load()
    types, by_hand = known_types(), hands()
    use = collections.defaultdict(list)
    fixed = {}
    for h in sorted(os.listdir(M.INC)):
        if not h.endswith('_globals.h'):
            for n in declared(open(M.INC + h).read()):
                fixed[n] = h, declared(open(M.INC + h).read())[n]
    for p, r in rows.items():
        if readability.is_game(p, r[0]):
            text = open(ROOT + '/' + p).read()
            for n, (t, d) in declared(text).items():
                use[n].append((p, t, d))
    mods = {f[:-len('_funcs.h')] for f in os.listdir(M.INC) if f.endswith('_funcs.h')}
    st = json.load(open(M.STATE))['where']
    out = {}
    for h in sorted(os.listdir(M.INC)):
        if h.endswith('_globals.h'):
            for n, (t, d) in declared(open(M.INC + h).read()).items():
                if n[:2] not in ('g_', 'D_') and not n.lower().endswith('vtable'):
                    continue
                ht, hm = by_hand.get(n, ('', ''))
                m = re.match(r'(.*?)\s*((?:\[.*\])?)$', ht)
                out[n] = {'type': m[1] or t, 'dims': m[2] if ht else d, 'mod': hm or h[:-len('_globals.h')],
                          'uses': [u[0] for u in use.get(n, [])], 'seen': {}}
    for n, us in use.items():
        if n in fixed:
            t, d = fixed[n][1]
            out[n] = {'type': t, 'dims': d, 'mod': '', 'home': fixed[n][0], 'uses': [u[0] for u in us], 'seen': {}}
            continue
        if n in out or len(us) < 2 and n not in by_hand:
            continue
        if re.search(r'_(?:iface)?[Vv]table$', n):
            by_hand[n] = 'char[]', ''
        elif n[:2] not in ('g_', 'D_') or n.endswith('_method'):
            continue
        votes = collections.Counter()
        for p, t, d in us:
            b = re.sub(r'\bconst\b|\*|\s', '', t)
            if b in types or b == n[2:]:
                real = 1000 if b in types else 500
            elif re.sub(r'const|unsigned|signed|\*', '', t).strip() in PRIM:
                real = 0 if b in ('void', 'int') else 30
            else:
                t, d, real = 'void *' if '*' in t else 'char', '' if '*' in t else '[]', -1
            votes[t.replace('const ', '') if b not in ('char', 'float') else t] += 1 + real
        t = votes.most_common(1)[0][0]
        ds = dims_of([d for _, u, d in us if u.replace('const ', '') == t.replace('const ', '')])
        if n[2:] in types and struct_name(t) in ('void', 'int', 'char', 'unsignedint', 'unsigned int'):
            t, ds = n[2:] + ('' if ds else ' *'), ''
        ht, hm = by_hand.get(n, ('', ''))
        if ht:
            m = re.match(r'(.*?)\s*((?:\[.*\])?)$', ht)
            t, ds = m[1], m[2]
        words = M.snake(n[2:] if n[:2] == 'g_' else n).split('_') if n[:2] != 'D_' else []
        mod = next(('_'.join(words[:k]) for k in range(len(words), 0, -1) if '_'.join(words[:k]) in mods), '')
        if not mod:
            c = collections.Counter(st.get(os.path.basename(p).rsplit('.', 1)[0], '')[:-len('_funcs.h')] for p, _, _ in us)
            c.pop('', None)
            mod = c.most_common(1)[0][0] if c else 'game'
        out[n] = {'type': t, 'dims': ds, 'mod': hm or mod, 'uses': [u[0] for u in us],
                  'seen': dict(collections.Counter(u + ' ' + d for _, u, d in us))}
    return out


def struct_name(t):
    return re.sub(r'\b(?:const|unsigned|signed)\b|\*|\s', '', t)


def write(gl):
    types = known_types()
    for f in os.listdir(M.INC):
        if f.endswith('_globals.h'):
            os.remove(M.INC + f)
    mods = collections.defaultdict(list)
    for n in gl:
        if 'home' not in gl[n]:
            mods[gl[n]['mod']].append(n)
    for mod, ns in sorted(mods.items()):
        inc, fwd, body = set(), set(), []
        for n in sorted(ns, key=lambda n: (n[:2] != 'g_', n)):
            g = gl[n]
            s = struct_name(g['type'])
            if s not in PRIM:
                if '*' in g['type'] and s not in ('ScreenStateFunc',):
                    fwd.add(s)
                elif s in types:
                    inc.add(types[s])
                else:
                    raise SystemExit('%s: type %s is in no header' % (n, g['type']))
            t = g['type']
            body.append('extern %s%s%s%s;\n' % (t, '' if t.endswith('*') else ' ', n, g['dims']))
        guard = 'GAME_%s_GLOBALS_H' % mod.upper()
        kind = {s: 'union' if re.search(r'\bunion %s\b' % s, open(M.INC + types[s]).read()) else 'struct' for s in fwd if s in types}
        text = '#ifndef %s\n#define %s\n\n' % (guard, guard)
        text += ''.join('#include "game/%s"\n' % h for h in sorted(inc)) + ('\n' if inc else '')
        text += ''.join('typedef %s %s %s;\n' % (kind.get(s, 'struct'), s, s) for s in sorted(fwd)) + ('\n' if fwd else '')
        text += M.CPP_OPEN + ''.join(body) + M.CPP_CLOSE + '\n#endif\n'
        open(M.INC + mod + '_globals.h', 'w').write(text)
    return len(mods)


def tidy(text):
    text = re.sub(r'(?:extern )?extern "C" \{\s*\}\n*|(?m:^)extern "C" \{\s*\}\n*', '', text)
    return re.sub(r'\n{3,}', '\n\n', text)


def include(text, headers):
    inc = ''.join('#include "game/%s"\n' % h for h in sorted(headers) if '"game/%s"' % h not in text)
    last = list(re.finditer(r'(?m)^#include [^\n]*\n', text))
    at = last[-1].end() if last else 0
    return text[:at] + inc + ('' if last else '\n') + text[at:]


def by_offset(text, g, mine, real, ctx):
    """Private struct of a global replaced by the shared one, fields found by their offsets."""
    shared, lay = Layout(ctx), Layout(ctx + '\n' + text)
    own = {f: (off, s, dims, kind) for f, off, s, kind, dims in lay.layout(mine)[0]}
    spots = collections.defaultdict(list)
    for off, s, dims, kind, path in adopt_globals.tree(shared, real):
        spots[off].append((s, dims, kind, path))
    names = {g} | set(re.findall(r'\b%s\s*[*&]+\s*(?:const\s+)?(\w+)' % mine, text)) | set(re.findall(r'\b%s\s+(\w+)\s*[;=]' % mine, text))

    def sub(m):
        if m[3] not in own:
            return m[0]
        off, s, dims, kind = own[m[3]]
        best = None
        for ss, sd, sk, path in spots.get(off, []):
            if (ss, sd, sk) == (s, dims, kind):
                return m[1] + m[2] + path
            if best is None or ss == s and not sd:
                best = path
        if best is None:
            raise KeyError('no field %s+%X' % (real, off))
        t = adopt_globals.ctype(kind)
        lead = m[1] + m[2] + best
        return '((%s *)&%s)' % (t, lead) if dims else '(*(%s *)&%s)' % (t, lead)

    text = re.sub(r'(?<![\w.>])(%s)(\s*(?:\.|->)\s*)(\w+)\b' % '|'.join(map(re.escape, names)), sub, text)
    text = adopt_globals.drop_struct(text, mine)
    text = re.sub(r'(?m)^(?:typedef )?struct %s(?: %s)?;\n' % (mine, mine), '', text)
    return re.sub(r'\b(?:struct\s+)?%s\b' % mine, real, text)


def with_cast(text, g, old, dims, new, ndims):
    """The uses keep the type the source gave the global."""
    if dims or ndims or '*' not in old or '*' not in new:
        if not dims:
            text = re.sub(r'\b%s\.' % g, '((%s *)%s\0)->' % (old, '' if ndims else '&'), text)
        t = '((%s *)%s%s)' % (old, '' if ndims else '&', g) if dims else '(*(%s *)%s%s)' % (old, '' if ndims else '&', g)
        text = re.sub(r'&\s*%s\b(?!\s*[\[.])' % g, '((%s *)%s\0)' % (old, '' if ndims else '&'), text)
        return re.sub(r'\b%s\b' % g, lambda m: t, text).replace('\0', g)
    return re.sub(r'\b%s\b(?!\s*=[^=])' % g, '((%s)%s)' % (old, g), text)


def attempt(text, name, headers, choice, gl, seen, ctx, flags):
    x = drop(text, set(choice))
    for g, how in choice.items():
        if g not in seen:
            continue
        old, dims = seen[g]
        want = gl[g]
        mine, real = struct_name(old), struct_name(want['type'])
        if how == 'field':
            x = by_offset(x, g, mine, real, ctx)
        elif how == 'cast':
            x = with_cast(x, g, old, dims, want['type'], want['dims'])
    need = list(headers)
    for _ in range(4):
        ok, new, why = M.settle(name, tidy(include(x, need)), flags)
        m = re.search(r'incomplete (?:class|type)[^"]*"(\w+)"', why) or re.search(r'pointer to a complete object type', why)
        more = {TYPES[struct_name(gl[g]['type'])] for g in seen if struct_name(gl[g]['type']) in TYPES} - set(need) if m else set()
        if ok or not more:
            break
        need += sorted(more)
    return ok, new, why


def home(g):
    return g.get('home') or g['mod'] + '_globals.h'


def adopt_job(job):
    path, flags, gl, homes, ctx = job
    text = M.unsplit(open(ROOT + '/' + path).read())
    name = os.path.basename(path).rsplit('.', 1)[0]
    left, done = [], 0
    for h in sorted({home(gl[g]) for g in declared(text) if g in gl}):
        seen = {g: v for g, v in declared(text).items() if g in homes[h]}
        own = struct_bodies(text)
        ways, why = {}, ''
        for g, (old, dims) in seen.items():
            mine, real = struct_name(old), struct_name(gl[g]['type'])
            w = ['plain']
            if mine in own:
                w = ['field', 'plain', 'cast'] if real not in PRIM else ['plain', 'cast']
            elif clean(old) != gl[g]['type'] or dims != gl[g]['dims']:
                w.append('cast')
            ways[g] = w
        tries = [{g: w[0] for g, w in ways.items()}, {g: w[-1] for g, w in ways.items()}]
        tries += [{**tries[0], g: w} for g in ways for w in ways[g][1:]] + [{**tries[1], g: w} for g in ways for w in ways[g][:-1]]
        tries += [dict(zip(ways, c)) for c in itertools.islice(itertools.product(*ways.values()), 32)]
        got = None
        for c in [dict(t) for t in dict.fromkeys(tuple(t.items()) for t in tries)][:48]:
            try:
                ok, new, w = attempt(text, name, [h], c, gl, seen, ctx, flags)
            except (KeyError, AttributeError, IndexError, SyntaxError, NameError, ZeroDivisionError, ValueError) as e:
                ok, w = False, '%s %s' % (type(e).__name__, e)
            if ok:
                got = new
                break
            if not why or w.startswith('code'):
                why = w
        if got:
            text, done = got, done + 1
        else:
            left.append((h, sorted(seen), why[:110]))
    if done:
        open(ROOT + '/' + path, 'w').write(text)
    return path, done, left


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('steps', nargs='+', choices=('scan', 'write', 'adopt'))
    ap.add_argument('--files', default='')
    a = ap.parse_args()
    if 'scan' in a.steps:
        json.dump(scan(), open(STATE, 'w'))
    gl = json.load(open(STATE))
    if 'write' in a.steps:
        print('write: %d globals in %d headers' % (len(gl), write(gl)))
    if 'adopt' in a.steps:
        rows, ctx = matches.load(), adopt_types.read_headers()
        TYPES.update(known_types())
        homes = collections.defaultdict(set)
        for g in gl:
            homes[home(gl[g])].add(g)
        jobs = [(p, matches.flagset(*rows[p][1:]), gl, homes, ctx) for p in sorted({p for g in gl.values() for p in g['uses']})
                if re.search(a.files, os.path.basename(p)) and p in rows]
        full = part = 0
        for path, done, left in M.pool(adopt_job, jobs, 2):
            for l in left:
                print('LEFT', path, *l, flush=True)
            full += not left
            part += bool(left)
        print('adopt: %d files complete, %d not' % (full, part))


if __name__ == '__main__':
    main()
