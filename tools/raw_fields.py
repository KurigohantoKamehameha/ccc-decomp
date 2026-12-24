#!/usr/bin/env python3
"""Turn raw offset accesses through an untyped first parameter into fields of the module's shared struct.

The struct is the one most other functions with the same prefix (Actor_, BattleHud_, ...) take. A file is written only
when it still compiles to the original code.

  python3 tools/raw_fields.py files...
"""
import collections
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
from adopt_header import Layout
from tidy import definition, split_args

RAW = r'(?:void|int|unsigned int|char|unsigned char|short|float|S\d?|O|struct S\d?|struct O)'
SIZE = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4, 'float': 4}
TYPES = {}
HOME = {}
CTX = {}


def first(text, name):
    d = definition(text, name)
    a = split_args(text[d[1] + 1:d[2]].rsplit(')', 1)[0]) if d else []
    return re.match(r'(?:const )?(?:struct )?([\w ]+?)\s*\*\s*(\w+)$', a[0]) if a else None


def collect(rows):
    seen = collections.defaultdict(collections.Counter)
    for h in os.listdir(os.path.join(ROOT, 'include', 'game')):
        for m in re.finditer(r'^}\s*(\w+);', open(os.path.join(ROOT, 'include', 'game', h)).read(), re.M):
            HOME.setdefault(m.group(1), 'game/' + h)
    for p in rows:
        if not p.startswith('src/'):
            continue
        name = os.path.splitext(os.path.basename(p))[0]
        m = first(open(os.path.join(ROOT, p)).read(), name)
        if m and '_' in name and m.group(1) in HOME:
            seen[name.split('_')[0]][m.group(1)] += 1
    for k, c in seen.items():
        t, n = c.most_common(1)[0]
        if n >= 2 and n * 4 >= 3 * sum(c.values()):
            TYPES[k] = t


def field(lay, t, off, kind):
    """Path of the member of struct t at off when it has the wanted scalar type."""
    path = ''
    while True:
        for f, o, s, k, dims in lay.layout(t)[0]:
            n = 1
            for d in dims:
                n *= d
            if not o <= off < o + s * n or f.startswith('pad'):
                continue
            path += ('.' if path else '') + f
            off -= o
            if dims:
                if len(dims) > 1:
                    return None
                path += '[%d]' % (off // s)
                off %= s
            break
        else:
            return None
        if k[0] != 'struct':
            return (path, s) if not off else None
        t = k[1]


def convert(text, name):
    m = first(text, name)
    t = TYPES.get(name.split('_')[0])
    if not m or not t or m.group(1) == t or not re.match(RAW + '$', m.group(1)):
        return
    old, v = m.group(1), m.group(2)
    d = definition(text, name)
    head = text[:d[0]]
    if re.search(r'\b(?:struct|typedef[^;]*)\s+%s\b' % t, head):
        return
    step = SIZE.get(old, 1)
    inc = '#include "%s"\n' % HOME[t]
    pre = head if inc in head else inc + head
    lay = Layout(CTX['h'] + '\n' + head)
    if t not in lay.bodies or re.search(r'const char \*\s*%s\b' % v, text[d[1]:d[2]]):
        return
    sig, body = text[d[0]:d[2]], text[d[2]:]
    left = [0]

    def path(off, kind):
        got = field(lay, t, off, kind)
        if got and got[1] == SIZE.get(kind.strip(), 4 if '*' in kind else 0):
            return got[0]
        left[0] += 1

    def cast(m):
        p = path(int(m.group(2), 0), m.group(1))
        return '%s->%s' % (v, p) if p else m.group(0)

    def index(m):
        p = path(int(m.group(1), 0) * step, old)
        return '%s->%s' % (v, p) if p else m.group(0)

    def member(m):
        for f, o, s, k, dims in lay.layout(old.replace('struct ', ''))[0]:
            if f == m.group(1) and not dims and k[0] != 'struct':
                got = field(lay, t, o, '')
                if got and got[1] == s:
                    return '%s->%s' % (v, got[0])
        left[0] += 1
        return m.group(0)
    num = r'(0x[0-9A-Fa-f]+|\d+)'
    b = body
    if old in SIZE:
        b = re.sub(r'\b%s\[%s\]' % (v, num), index, b)
        b = re.sub(r'\*%s\b(?!\s*(?:\[|->))' % v, lambda m: '%s->%s' % (v, path(0, old) or '0'), b) if step > 1 else b
    b = re.sub(r'\(?\*\(((?:unsigned |signed )?\w+\s*\**)\*\)\(\((?:signed )?char \*\)\s*%s \+ %s\)\)?' % (v, num),
               lambda m: ('(' if m.group(0)[0] == '(' and m.group(0)[-2:] != '))' else '') + cast(m) if cast(m) != m.group(0) else m.group(0), b)
    if old.replace('struct ', '') in lay.bodies:
        b = re.sub(r'\b%s->(\w+)' % v, member, b)
    if old in SIZE and step > 1:
        b = re.sub(r'\(%s \+ %s\)' % (v, num), lambda m: '((char *)%s + 0x%X)' % (v, int(m.group(1), 0) * step), b)
        b = re.sub(r'(?<=[=(,])(\s*)%s \+ %s' % (v, num), lambda m: '%s(void *)((char *)%s + 0x%X)' % (m.group(1), v, int(m.group(2), 0) * step), b)
    if len(re.findall(r'\b%s->' % v, b)) == len(re.findall(r'\b%s->' % v, body)) and b == body or left[0]:
        raise ValueError('no field proves the type' if b == body else '%d offsets do not fit %s' % (left[0], t))
    s = re.sub(r'\b(?:struct )?%s\s*\*\s*%s\b' % (re.escape(old.replace('struct ', '')), v), '%s *%s' % (t, v), sig, count=1)
    clean = re.sub(r'^[^\n(]*\b%s\s*\([^;{}]*\);\n' % re.escape(name), '', pre, flags=re.M)
    for q in dict.fromkeys((clean, pre)):
        yield q + s + b, left[0]


def work(job):
    path, flags = job
    old = open(os.path.join(ROOT, path)).read()
    name = os.path.splitext(os.path.basename(path))[0]
    why = 'no struct'
    try:
        for new, left in convert(old, name):
            ok, why = adopt_types.compare(name, new, flags)
            if ok:
                return path, new, left
    except (ValueError, KeyError, IndexError, AttributeError) as e:
        why = '%s %s' % (type(e).__name__, e)
    return path, None, why


def main():
    rows = matches.load()
    CTX['h'] = adopt_types.read_headers()
    collect(rows)
    jobs = [(f, matches.flagset(*rows[f][1:])) for f in sys.argv[1:]]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, v, why in ex.map(work, jobs, chunksize=2):
            if v:
                n += 1
                open(os.path.join(ROOT, p), 'w').write(v)
                print('ok', p, '%d raw left' % why)
            else:
                print('kept', p, str(why)[:150])
    print('%d of %d rewritten' % (n, len(jobs)))


if __name__ == '__main__':
    main()
