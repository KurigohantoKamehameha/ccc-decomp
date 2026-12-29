#!/usr/bin/env python3
"""Replace the structs a source defines for itself by the shared ones of include/game.

What a private struct stands for comes from the source: it is cast from or to a shared struct, declared for a shared
global, has the name of a shared struct, or is the first parameter of a function of that module. Members are renamed by
offset, nested private structs go along, and missing casts are added. A source is only changed when it still compiles to
the original code. Needs libclang (pip install libclang).

  python3 tools/share_records.py [-v] [files...]
"""
import collections
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import chains
import cparse
import free_methods
import tweak
import use_headers
from cparse import K, T, RECORDS, record_name, size_of

RECS, GLOBS = {}, {}
CASTS = (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR)


VALUES = 'Pos2 Vec2A Vec2 Point2 Vec2Zero Vec2WA Pos2W Vec2W Vec3 Vec3A Pos3 Vec3WA Pos3W Vec3W Vec4A Vec4'.split()
COLORS = ['LayoutColor', 'ColorValue', 'Rgba']
COLOR = re.compile('Color|Colour|Tint|Rgba')


class Fail(Exception):
    pass


def behind(t):
    t = t.get_canonical()
    while t.kind in (T.POINTER, T.LVALUEREFERENCE, T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        t = (t.element_type if t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY) else t.get_pointee()).get_canonical()
    return record_name(t.get_declaration()) if t.kind == T.RECORD else ''


def strip(c):
    while c.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR) + CASTS:
        ch = [x for x in c.get_children() if x.kind.is_expression()]
        if not ch:
            break
        c = ch[-1]
    return c


class Source:
    def __init__(self, path, text):
        self.path, self.text, self.raw = path, text, text.encode()
        tu = cparse.parse(path, text)
        self.recs, self.span, self.members = {}, {}, []
        self.names = collections.defaultdict(list)
        self.externs = {}
        self.parent = {}
        self.votes = collections.defaultdict(collections.Counter)
        self.walk(tu.cursor, None)

    def here(self, c):
        return c.location.file and c.location.file.name == self.path

    def walk(self, c, fn):
        for x in c.get_children():
            top = c.kind in (K.TRANSLATION_UNIT, K.LINKAGE_SPEC, K.UNEXPOSED_DECL)
            if top and not self.here(x):
                continue
            inner = fn
            if x.kind in RECORDS and x.is_definition() and top and record_name(x):
                self.recs[record_name(x)] = cparse.record(x)
                self.span.setdefault(record_name(x), (x.extent.start.offset, x.extent.end.offset))
            elif x.kind == K.TYPEDEF_DECL and top:
                t = x.type.get_canonical()
                d = t.get_declaration()
                if t.kind == T.RECORD and d.location.file and d.location.file.name == self.path and d.is_definition():
                    if x.extent.start.offset <= d.extent.start.offset:
                        self.recs[x.spelling] = cparse.record(d)
                        self.span[x.spelling] = (x.extent.start.offset, x.extent.end.offset)
            elif x.kind in (K.FUNCTION_DECL, K.CXX_METHOD) and x.is_definition():
                inner = x
            elif x.kind == K.VAR_DECL and top:
                if x.spelling in GLOBS and x.storage_class == cparse.C.StorageClass.EXTERN:
                    self.externs[x.spelling] = (x.extent.start.offset, x.extent.end.offset)
                    want = GLOBS[x.spelling][1]
                    while want[0] == 'a':
                        want = want[2]
                    if want[0] in 'pr' and behind(x.type) and want[1]:
                        self.votes[behind(x.type)][want[1]] += 20
            elif x.kind in (K.MEMBER_REF_EXPR, K.MEMBER_REF):
                f = x.referenced
                if f and f.kind == K.FIELD_DECL and f.location.file and f.location.file.name == self.path:
                    self.members.append((x, f))
                    self.parent[x.hash] = c
            elif x.kind in CASTS:
                s = strip(x)
                a, b = behind(x.type), behind(s.type)
                if a and b and a != b:
                    self.votes[a][b] += 5
                    self.votes[b][a] += 5
                elif a and not b and fn and s.kind == K.DECL_REF_EXPR and s.referenced and s.referenced.kind == K.PARM_DECL:
                    ps = list(fn.get_arguments())
                    if ps and s.referenced == ps[0] and '_' in fn.spelling:
                        self.votes[a][fn.spelling.split('_')[0]] += 1
            if x.kind == K.PARM_DECL and c.kind == K.FUNCTION_DECL and '_' in c.spelling and behind(x.type):
                if list(c.get_arguments())[:1] == [x]:
                    self.votes[behind(x.type)][c.spelling.split('_')[0]] += 1
            if x.kind in (K.TYPE_REF,) and x.referenced:
                self.names[x.referenced.spelling].append(x.location.offset)
            self.walk(x, inner)

    def word(self, off):
        m = re.match(rb'\w+', self.raw[off:off + 80])
        return m.group(0).decode() if m else ''


def fits(d, s, subs):
    """Can a member of type d be read through one of type s? Nested private structs that have to follow go to subs."""
    if d[0] == 'a' and s[0] == 'a':
        return fits(d[2], s[2], subs)
    if d[0] == 'r':
        if s[0] != 'r' or not d[1] or not s[1]:
            return False
        if d[1] != s[1]:
            subs.append((d[1], s[1]))
        return True
    if d[0] == 'p':
        if s[0] == 'p' and d[1] != s[1] and d[1] and s[1]:
            subs.append((d[1], s[1], 'soft'))
        return s[0] == 'p' or s[0] == 's' and s[2] == 4 and s[3] != 'f'
    if d[0] == 's':
        if s[0] == 'p':
            return d[2] == 4 and d[3] != 'f'
        return s[0] == 's' and s[2] == d[2] and (s[3] == d[3] or 'f' not in (s[3], d[3]))
    return d[0] == s[0]


def find(recs, sname, off, d, depth=0):
    """[(path, nested pairs)] of the members of sname at this offset that can stand for type d, best first."""
    out = []
    for name, at, size, t in recs[sname]['fields']:
        if not at <= off < at + max(size, 1):
            continue
        subs = []
        if at == off and t[0] in 'ra' and size_of(t) > 4 and d[0] == 'a' and d[2][0] == 's' and d[2][2] == 1 and (t[0] == 'r' or t[2][0] != 's'):
            out.append(('&' + name, []))
        if at == off and fits(d, t, subs) and not (d[0] == 'a' and size_of(d) > max(size, 4) and size):
            out.append((name, subs))
        if name.startswith('pad'):
            continue
        rest, path = off - at, name
        while t[0] == 'a' and size_of(t[2]):
            path += '[%d]' % (rest // size_of(t[2]))
            rest, t = rest % size_of(t[2]), t[2]
            subs = []
            if rest == 0 and d[0] != 'a' and t[0] != 'r' and fits(d, t, subs):
                out.append((path, subs))
        if t[0] == 'r' and t[1] in recs and depth < 5:
            out += [(path + '.' + p if p else path, s) for p, s in find(recs, t[1], rest, d, depth + 1)]
    return [x for x in out if not x[0].startswith('pad')] + [x for x in out if x[0].startswith('pad') and d[0] == 'a']


def plan(src, first, second, soft):
    """Byte edits that turn private struct first (and what hangs on it) into second."""
    todo, done = [(first, second)], {}
    renames = {}
    while todo:
        p, s = todo.pop()
        if p in done:
            if done[p] != s:
                raise Fail('%s is both %s and %s' % (p, done[p], s))
            continue
        if p not in src.recs:
            raise Fail('%s for shared %s' % (p, s))
        if s not in RECS:
            raise Fail('no shared ' + s)
        done[p] = s
        if s in src.recs and s != p:
            todo.append((s, s))
        if src.recs[p]['methods'] or src.recs[p]['base']:
            raise Fail('%s has methods or a base' % p)
        used = {f.spelling for _, f in src.members if record_name(f.semantic_parent) in ('', p) or behind(f.semantic_parent.type) == p}
        for name, off, size, d in src.recs[p]['fields']:
            if name not in used:
                continue
            hits = find(RECS, s, off, d)
            if not hits:
                raise Fail('%s.%s (0x%X %s) is not in %s' % (p, name, off, d, s))
            path, subs = hits[0]
            renames[p, name] = path
            for x in subs:
                if x[0] in src.recs and (len(x) == 2 or soft):
                    todo.append(x[:2])
                elif len(x) == 2 and not (soft and x[0] in RECS and [f[1:3] for f in RECS[x[0]]['fields'][:2]] == [f[1:3] for f in RECS[x[1]]['fields'][:2]]):
                    raise Fail('%s.%s is a %s, not %s' % (p, name, x[1], x[0]))
    edits, heads = {}, []
    for x, f in src.members:
        p = record_name(f.semantic_parent) or next((n for n in done if any(f.spelling == a[0] for a in src.recs[n]['fields'])), '')
        t = f.semantic_parent.type.get_canonical()
        if p not in done and any(behind(t) == q for q in done):
            p = behind(t)
        if p not in done:
            continue
        at = x.location.offset
        if src.word(at) != f.spelling:
            raise Fail('member %s comes from a macro' % f.spelling)
        if (p, f.spelling) not in renames:
            raise Fail('member %s.%s' % (p, f.spelling))
        path = renames[p, f.spelling]
        if '&' in path:
            up = src.parent[x.hash]
            if up.kind == K.ARRAY_SUBSCRIPT_EXPR or x.extent.start.offset >= at:
                raise Fail('%s is used as bytes' % f.spelling)
            path = path.replace('&', '')
            heads.append(x.extent.start.offset)
        edits[at] = (len(f.spelling), path)
    for p, s in done.items():
        a, b = src.span[p]
        body = src.raw
        while b < len(body) and body[b:b + 1] != b';':
            b += 1
        b += 1
        if p != s:
            for m in re.finditer(rb'(?<!")\b%s\b' % p.encode(), body):
                if a <= m.start() < b or body[max(0, m.start() - 1):m.start()] in (b'.', b'>'):
                    continue
                if m.start() not in edits:
                    edits[m.start()] = (len(p), s)
        for at in [e for e in edits if a <= e < b]:
            del edits[at]
        edits[a] = (b - a, '')
    for at in heads:
        n, new = edits.get(at, (0, ''))
        edits[at] = n, '(char *)&' + new
    raw = src.raw
    for at in sorted(edits, reverse=True):
        n, new = edits[at]
        raw = raw[:at] + new.encode() + raw[at + n:]
    text = raw.decode()
    for g in src.externs:
        want = GLOBS[g][1]
        while want[0] == 'a':
            want = want[2]
        if len(want) > 1 and want[1] in done.values():
            text = re.sub(r'(?m)^[ \t]*extern (?:"C" )?(?:struct )?%s \*?%s(?:\[\w*\])*;[ \t]*\n' % (want[1], g), '', text)
            text = tweak.include(text, GLOBS[g][0])
    for s in set(done.values()):
        text = re.sub(r'(?m)^(?:typedef )?struct %s(?: %s)?;[ \t]*\n' % (s, s), '', text)
        text = tweak.include(text, RECS[s]['header'])
    text = re.sub(r'\((\w+) \*\)\(\(\1 \*\)', r'((\1 *)', text)
    text = re.sub(r'(\((?:struct )?\w+ \*\)|\(void \*\))\(char \*\)&([\w.\->]+)', r'\1&\2', text)
    text = re.sub(r'(\((?:struct )?\w+ \*\))\(\(char \*\)&([\w.\->\[\]]+)\)', r'\1&\2', text)
    text = re.sub(r'extern "C" \{\s*\}\n*', '', text)
    return re.sub(r'\n{3,}', '\n\n', text), done


def name_self(text, s):
    """Call the self of free_methods.py after its type."""
    var = s[0].lower() + s[1:]

    def one(m):
        return m[0] if re.search(r'\b%s\b' % var, m[0]) else re.sub(r'\bself\b', var, m[0])
    return re.sub(r'(?ms)^inline [^\n]*\b%s \*self\b.*?^ *\}$' % s, one, text)


def hasattr_method(s, name):
    return name in RECS[s]['methods']


def virtuals(src, p):
    a, b = src.span[p]
    return re.findall(r'virtual [\w \*]*?(~?\w+)\(', src.raw[a:b].decode())


def loose(src, p, s):
    """Like plan for one struct, with casts where the members are of another type."""
    left = [m for m in src.recs[p]['methods'] if m != p and not m.startswith(('operator', '~'))]
    if left and len(left) <= 2 and hasattr_method(s, 'Draw') and left == virtuals(src, p)[-len(left):]:
        text = re.sub(r'(?<=\.|>)%s\(\)' % left[-1], 'Draw()', src.text)
        src = Source(src.path, text)
        left = []
    if left:
        raise Fail('%s has the method %s' % (p, left[0]))
    text = src.text
    if p != s:
        for q in src.recs:
            if q == s:
                text = re.sub(r'\b%s\b' % q, q + 'View', text)
        src = Source(src.path, text)
    try:
        text = chains.Chains(src.path, text, p, s, RECS, {}, fits).text()
    except chains.Fail as e:
        raise Fail('%s: %s' % (p, e))
    new = Source(src.path, text)
    if p not in new.span:
        raise Fail('lost ' + p)
    raw = text.encode()
    a, b = new.span[p]
    while raw[b:b + 1] != b';':
        b += 1
    text = (raw[:a] + raw[b + 1:]).decode()
    text = re.sub(r'(?m)^(?:typedef )?struct (%s|%s)(?: \1)?;[ \t]*\n' % (p, s), '', text)
    if p != s:
        text = re.sub(r'(?<![.>\w"])%s\b' % p, s, text)
    text = name_self(text, s)
    for g in src.externs:
        want = GLOBS[g][1]
        while want[0] == 'a':
            want = want[2]
        if len(want) > 1 and want[1] == s:
            text = re.sub(r'(?m)^[ \t]*extern (?:"C" )?(?:struct )?%s \*?%s(?:\[\w*\])*;[ \t]*\n' % (s, g), '', text)
            text = tweak.include(text, GLOBS[g][0])
    text = tweak.include(text, RECS[s]['header'])
    text = re.sub(r'\((\w+) \*\)\(\(\1 \*\)', r'((\1 *)', text)
    text = re.sub(r'extern "C" \{\s*\}\n*', '', text)
    return re.sub(r'\n{3,}', '\n\n', text), {p: s}


def settle(path, text, flags):
    """use_headers.settle, moving private structs out of the way of a shared one with the same name."""
    for _ in range(6):
        new, err = use_headers.settle(path, text, flags)
        m = re.match(r'invalid redeclaration of type name "(\w+)"', err or '')
        if new or not m or m[1] not in RECS or re.search(r'\b%sView\b' % m[1], text):
            return new, err
        text = re.sub(r'(?<![.>\w"])%s\b' % m[1], m[1] + 'View', text)
    return new, err


def candidates(src, p):
    out = [s for s, _ in src.votes[p].most_common() if s in RECS and s != p]
    # a vote through another private struct
    for q, _ in src.votes[p].most_common():
        if q in src.recs:
            out += [s for s, _ in src.votes[q].most_common(3) if s in RECS and s != p]
    if p in RECS:
        out.insert(0, p)
    if src.recs[p]['base'] in RECS:
        out.insert(0, src.recs[p]['base'])
    if not out:
        shape = [(off, d[2:]) for _, off, _, d in src.recs[p]['fields'] if d[0] == 's']
        if shape and (shape[0][1][1] == 'f' or COLOR.search(p)):
            out = [v for v in VALUES if v in RECS and [(off, d[2:]) for _, off, _, d in RECS[v]['fields']][:len(shape)] == shape]
            if COLOR.search(p):
                out += COLORS
    return list(dict.fromkeys(out))[:9]


def work(job):
    path, flags = job
    text = open(tweak.ROOT + '/' + path).read()
    log, n = {}, 0
    tried = set()
    while True:
        src = Source(path, text)
        for p in src.recs:
            if p in tried:
                continue
            tried.add(p)
            why = []
            hit = None
            if src.recs[p]['methods']:
                flat = free_methods.free(path, text, p)
                if flat and tweak.good(path, flat, flags) and len(Source(path, flat).recs[p]['methods']) < len(src.recs[p]['methods']):
                    src = Source(path, flat)
            for s in candidates(src, p):
                for how in (lambda: plan(src, p, s, True), lambda: plan(src, p, s, False), lambda: loose(src, p, s)):
                    try:
                        new, done = how()
                    except Fail as e:
                        why.append('%s: %s' % (s, e))
                        continue
                    new, err = settle(path, new, flags)
                    if new:
                        hit = new, done
                        break
                    why.append('%s: %s' % (s, err))
                if hit:
                    break
            if hit:
                text = hit[0]
                n += len(hit[1])
                log[p] = 'OK ' + ' '.join('%s->%s' % x for x in hit[1].items())
                break
            log[p] = ' / '.join(dict.fromkeys(why)) or 'no evidence'
        else:
            break
    if n:
        open(tweak.ROOT + '/' + path, 'w').write(text)
    return path, n, log


def main():
    os.chdir(tweak.ROOT)
    with ProcessPoolExecutor(12, mp_context=mp.get_context('fork')) as ex:
        for a, b in zip((RECS, GLOBS), cparse.headers(ex)):
            a.update(b)
    verbose = '-v' in sys.argv
    names = [x for x in sys.argv[1:] if x != '-v']
    total = left = 0
    for path, n, log in tweak.pool(work, tweak.files(names)):
        total += n
        for p, w in log.items():
            left += not w.startswith('OK')
            if verbose or w.startswith('OK'):
                print(path[4:], p, '|', w[:260])
    print(total, 'replaced,', left, 'left')


if __name__ == '__main__':
    main()
