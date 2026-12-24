#!/usr/bin/env python3
"""Move the sources of one class onto a shared header struct.

A private struct counts as class T when a pointer to it is the first parameter of a function whose name
starts with one of the prefixes, or when a global named with --global points to it. Sources that work on
raw offsets (`*(int *)(p + 0x50)`, `M2C_FIELD(p, int *, 0x50)`, `p[0x14]`) are converted as well when the
first parameter of their own function is the object. Fields the header lacks are taken out of its char pads
and named fXXX by offset. Nothing is written unless the source still compiles to the original code.

--absorb names an older header whose structs the new one replaces.

  python3 tools/adopt_class.py game/osioki.h Osioki --prefix Osioki_ --global g_Osioki [files...]
  python3 tools/adopt_class.py --list list.txt    lines of HEADER TYPE PREFIX GLOBAL, all sources at once, headers unchanged
"""
import argparse
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_types as at
import adopt_vectors
import matches
import rename_private
from adopt_header import Layout, PRIM, strip_methods

ROOT = matches.ROOT
PLAN = at.plan
PATHS = {}
FORCED = []
KEEP = []
NUM = r'(?:0x[0-9A-Fa-f]+|\d+)'
SCALAR = {'undefined4': 'int', 'undefined2': 'unsigned short', 'undefined1': 'unsigned char', 'undefined': 'unsigned char',
          'uint': 'unsigned int', 'ushort': 'unsigned short', 'byte': 'unsigned char', 'uchar': 'unsigned char',
          's32': 'int', 'u32': 'unsigned int', 's16': 'short', 'u16': 'unsigned short', 's8': 'signed char',
          'u8': 'unsigned char', 'f32': 'float', 'bool': 'unsigned char', 'M2C_UNK': 'int', 'undefined8': 'long long'}


def private_types(text, prefixes, globs):
    bodies = Layout(text).bodies
    if FORCED:
        return [q for p in FORCED for q in (p, p + 'View') if q in bodies]
    pre = '|'.join(map(re.escape, prefixes))
    found = {}
    for m in re.finditer(r'\b(?:%s)\w*\s*\(\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*\*' % pre, text):
        if m.group(1) in bodies:
            found[m.group(1)] = found.get(m.group(1), 0) + 1
    for g in globs:
        for m in re.finditer(r'\b(\w+)\s*\*\s*%s\b' % re.escape(g), text):
            if m.group(1) in bodies:
                found[m.group(1)] = found.get(m.group(1), 0) + 5
    return sorted(found, key=found.get, reverse=True)


def leaf_at(lay, tname, off, size, kind):
    for o, s, k, p in lay.leaves(tname):
        if o == off and s == size and (kind is None or at.kind_of(k) == kind) and 'pad' not in p.split('.')[-1][:3]:
            return p
    return None


def top_at(lay, tname, off):
    for n, o, s, k, dims in lay.layout(tname)[0]:
        if o == off and not n.startswith('pad'):
            return n, k, dims
    for n, o, s, k, dims in lay.layout(tname)[0]:
        total = s
        for d in dims:
            total *= d
        if o < off < o + total and k[0] == 'struct' and not n.startswith('pad'):
            i, r = divmod(off - o, s)
            path = n + ('[%d]' % i if dims else '')
            if not r:
                return path, k, []
            sub = top_at(lay, k[1], r)
            if sub:
                return path + '.' + sub[0], sub[1], sub[2]
    return None


class Raw:
    """Rewrite offset arithmetic on one variable into field accesses."""

    def __init__(self, text, var, scale, tname, lay):
        self.text, self.var, self.scale, self.tname, self.lay = text, var, scale, tname, lay
        self.add = {}
        self.big = lay.layout(tname)[1] >= 0xB0 and any(f[1] == 0x44 for f in lay.layout(tname)[0])

    def field(self, off, ctype):
        t = ' '.join(ctype.split())
        ptr = t.endswith('*')
        base = SCALAR.get(t, t)
        if ptr:
            size, kind = 4, 'i'
        elif base in PRIM:
            size, kind = PRIM[base][0], 'f' if PRIM[base][1] == 'f' else 'i'
        else:
            raise KeyError('type ' + t)
        p = leaf_at(self.lay, self.tname, off, size, kind)
        if p:
            return '%s->%s' % (self.var, p), None
        if leaf_at(self.lay, self.tname, off, size, None):
            raise KeyError('kind of 0x%X' % off)
        if off < 0x34 and self.big:
            raise KeyError('offset 0x%X is in the list base' % off)
        self.add[off] = (size, '%s f%X;' % ('void *' if ptr else base, off))
        return '%s->f%X' % (self.var, off), None

    def address(self, off):
        hit = top_at(self.lay, self.tname, off)
        if hit:
            n, k, dims = hit
            return '%s%s->%s' % ('' if dims else '&', self.var, n)
        self.add.setdefault(off, (4, 'char f%X[4];' % off))
        return '%s->f%X' % (self.var, off)

    def run(self):
        v, t = re.escape(self.var), self.text
        cast = r'(?:\(\s*(?:s8|char|unsigned char|u8|int|undefined|byte)\s*\*?\s*\)\s*)?'
        obj = r'(?:\(\s*%s(?:\(\s*%s\s*\)|%s)\s*\)|%s\(\s*%s\s*\)|%s%s)' % (cast, v, v, cast, v, cast, v)
        at_off = r'\(\s*%s\s*\+\s*(%s)\s*\)' % (obj, NUM)
        k = lambda m, i: int(m.group(i), 0) * (self.scale if not re.search(r'\*\s*\)', m.group(0).split('+')[0].split(')', 1)[-1]) else 1)
        t = re.sub(r'\bM2C_FIELD\(\s*%s\s*,\s*([\w ]+?(?:\s*\*)*)\s*\*\s*,\s*(%s)\s*\)' % (obj, NUM),
                   lambda m: self.field(int(m.group(2), 0), m.group(1))[0], t)
        t = re.sub(r'\(\s*\*\s*\(\s*\(\s*([\w ]+?(?:\s*\*)*)\s*\*\s*\)\s*%s\s*\)\s*\)' % at_off,
                   lambda m: self.field(k(m, 2), m.group(1))[0], t)
        t = re.sub(r'\*\s*\(\s*\(\s*([\w ]+?(?:\s*\*)*)\s*\*\s*\)\s*%s\s*\)' % at_off,
                   lambda m: self.field(k(m, 2), m.group(1))[0], t)
        t = re.sub(r'\*\s*\(\s*([\w ]+?(?:\s*\*)*)\s*\*\s*\)\s*%s' % at_off,
                   lambda m: self.field(k(m, 2), m.group(1))[0], t)
        if self.scale > 1:
            t = re.sub(r'(?<![\w>.])%s\s*\[\s*(%s)\s*\]' % (v, NUM), lambda m: self.field(int(m.group(1), 0) * self.scale, self.elem)[0], t)
            t = re.sub(r'(?<![\w>.&])\*\s*%s\s*(?==[^=])' % v, lambda m: self.field(0, self.elem)[0] + ' ', t)
        t = re.sub(at_off, lambda m: '((char *)%s)' % self.address(int(m.group(1), 0) * (1 if re.search(r'\(\s*(?:s8|char|u8|int|undefined|byte)', m.group(0)) else self.scale)), t)
        t = re.sub(r'(?<=[(,=])\s*%s\s*\+\s*(%s)\s*(?=[,)])' % (v, NUM), lambda m: ' (char *)' + self.address(int(m.group(1), 0) * self.scale), t)
        return t


def raw_texts(name, text, tname, header, lay):
    """Variants of a source without a struct: the first parameter becomes `T *`."""
    m = re.search(r'\b%s\s*\(\s*(const\s+)?((?:unsigned\s+|struct\s+)?\w+)\s*(\**)\s*(\w+)\s*([,)])(?=[^;{]*\{)' % re.escape(name), text)
    if not m:
        return
    ctype, stars, var = m.group(2), m.group(3), m.group(4)
    if ctype in Layout(text).bodies or len(stars) > 1:
        return
    scale = 1
    if stars and ctype not in ('void', 'char', 'undefined', 'byte', 's8', 'u8'):
        base = SCALAR.get(ctype, ctype)
        if base not in PRIM:
            return
        scale = PRIM[base][0]
    r = Raw(text, var, scale, tname, lay)
    r.elem = ctype
    try:
        new = r.run()
    except KeyError as e:
        yield None, e.args[0]
        return
    if new == text:
        return
    new = re.sub(r'(\b%s\s*\(\s*)(?:const\s+)?(?:unsigned\s+|struct\s+)?\w+\s*\**\s*%s\b' % (re.escape(name), re.escape(var)), r'\1%s *%s' % (tname, var), new)
    if '#include "%s"' % header not in new:
        incs = list(re.finditer(r'^#include .*\n', new, re.M))
        p = incs[-1].end() if incs else 0
        new = new[:p] + '#include "%s"\n' % header + ('' if incs else '\n') + new[p:]
    yield new, r.add


def member_types(body):
    """Declared type of every data member of a struct body, with the pointer stars."""
    out = {}
    for decl in strip_methods(body).split(';'):
        parts = decl.strip().split(',')
        m = re.match(r'^((?:const |struct |volatile )*(?:(?:unsigned|signed)(?: (?:char|short|int|long))?|\w+))\b\s*(.*)$', parts[0].strip(), re.S)
        if not m:
            continue
        for it in [m.group(2)] + parts[1:]:
            q = re.match(r'^\s*((?:\*|const|\s)*)(\w+)\s*((?:\[[^\]]*\])*)\s*$', it)
            if q:
                out[q.group(2)] = (m.group(1) + ' ' + '*' * q.group(1).count('*')).strip()
    return out


def plan_cast(rest, ptype, tname, lay_file, lay_h):
    """Like adopt_types.plan, but a field of another type becomes a cast through the address of the shared one."""
    named, pads, tsize = at.shared_fields(lay_h, tname)
    types = member_types(lay_file.bodies[ptype][0])
    fields, _, _ = lay_file.layout(ptype)
    ren, add, whole = {}, {}, {}
    for fname, off, s, kind, dims in fields:
        if not at.uses(fname, rest):
            continue
        n = 1
        for d in dims:
            n *= d
        hit = top_at(lay_h, tname, off)
        leaf = None
        if not dims and kind[0] != 'struct':
            leaf = leaf_at(lay_h, tname, off, s, at.kind_of(kind))
        if leaf:
            hk = next(k for o, _, k, p in lay_h.leaves(tname) if p == leaf)
            if hk == kind or (hk[0] == 'prim' and kind[0] == 'prim' and at.PRIM[hk[1]] == at.PRIM[kind[1]]):
                ren[fname] = leaf
                continue
            path = leaf
        elif hit:
            path = hit[0]
            if kind[0] == 'struct' and hit[1] == kind and bool(hit[2]) == bool(dims):
                ren[fname] = path
                continue
        elif any(a <= off and off + s * n <= b for a, b in pads) and off + s * n <= tsize:
            if off < 0x34 and any(f[0] == 'vtable' and f[1] == 0x44 for f in lay_h.layout(tname)[0]):
                return None, 'field %s at 0x%X is in the task base' % (fname, off)
            path = 'f%X' % off
            ct = types.get(fname, 'int') if kind[0] != 'struct' and types.get(fname) else 'char'
            if ct.endswith('*'):
                ct = 'void *'
            if kind[0] == 'struct' or '*' not in ct and SCALAR.get(ct, ct) not in PRIM:
                add[off] = (s * n, 'char %s[0x%X];' % (path, s * n))
            else:
                add[off] = (s * n, '%s %s%s;' % (SCALAR.get(ct, ct), path, ''.join('[%d]' % d for d in dims)))
                if ct != 'void *' or types[fname] == 'void *':
                    ren[fname] = path
                    continue
        else:
            return None, 'field %s at 0x%X does not fit' % (fname, off)
        ct = types.get(fname)
        if not ct:
            return None, 'type of %s' % fname
        if len(dims) > 1:
            whole[fname] = '!(%s (*)%s)&%%s%s' % (ct, ''.join('[%d]' % d for d in dims[1:]), path)
        elif dims:
            whole[fname] = '!(%s *)&%%s%s' % (ct, path)
        else:
            whole[fname] = '!*(%s *)&%%s%s' % (ct, path)
    return (ren, add, whole), None


def methods_of(body):
    """The member functions of a struct body."""
    data = strip_methods(body)
    out, i = [], 0
    kept = [d.strip() + ';' for d in data.split(';') if d.strip()]
    rest = body
    for d in kept:
        rest = rest.replace(d, '', 1)
    return rest.strip() if '(' in rest else ''


def with_view(text, ptype, tname, header, ctx):
    """Keep the inline methods of a private struct in a view that adds no fields."""
    body = Layout(text).bodies[ptype][0]
    meth = methods_of(body)
    if not meth:
        return None
    new, ren, add = at.rewrite(text, ptype, tname, header, ctx)
    view = tname + 'View'
    lay_file, lay_h = Layout(ctx + text), Layout(ctx)
    ren = dict(ren)
    for fname, off, s, kind, dims in lay_file.layout(ptype)[0]:
        if fname not in ren and re.search(r'(?<![\w.>])%s\b' % re.escape(fname), meth):
            leaf = leaf_at(lay_h, tname, off, s, at.kind_of(kind)) if kind[0] != 'struct' and not dims else (top_at(lay_h, tname, off) or [None])[0]
            if not leaf:
                raise KeyError('method uses %s' % fname)
            ren[fname] = leaf
    for a, b in sorted(ren.items(), key=lambda x: -len(x[0])):
        if '.' not in a and '[' not in a:
            meth = re.sub(r'(?<![\w.>])%s\b' % re.escape(a), b, meth)
    meth = re.sub(r'\b%s\b' % re.escape(ptype), view, meth)
    incs = list(re.finditer(r'^#include .*\n', new, re.M))
    at_ = max(incs[-1].end(), text_types_end(new, meth)) if incs else 0
    head, tail = new[:at_], new[at_:]
    tail = re.sub(r'\b%s\b' % re.escape(tname), view, tail)
    return head + 'struct %s : %s {\n    %s\n};\n' % (view, tname, meth) + tail, ren, add


def text_types_end(text, meth):
    """End of the last struct, union or typedef in the source that the methods mention."""
    end = 0
    for m in re.finditer(r'^(?:typedef\s+)?(?:struct|union)\b[^;{}()]*\{', text, re.M):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += (text[i] == '{') - (text[i] == '}')
            i += 1
        stop = text.find(';', i)
        if stop < 0:
            continue
        names = re.findall(r'\w+', m.group(0)) + re.findall(r'\w+', text[i:stop])
        if any(n not in ('typedef', 'struct', 'union', 'aligned', '__attribute__') and not n.isdigit() and re.search(r'\b%s\b' % re.escape(n), meth) for n in names):
            nl = text.find('\n', stop)
            end = max(end, stop + 1 if nl < 0 else nl + 1)
    return end


def decollide(text, header):
    """Rename private types that would clash with a type the shared header brings in."""
    theirs = set(Layout(at.reach([header])).bodies)
    for n in Layout(text).bodies:
        if n in theirs and not re.search(r'\b%sView\b' % re.escape(n), text):
            text = re.sub(r'(?<!")\b%s\b(?![^\n"]*\.h")' % re.escape(n), n + 'View', text)
    return text


def write(path, text):
    with open(path + '.tmp', 'w') as f:
        f.write(text)
    os.replace(path + '.tmp', path)


def attempt(path, name, flags, tname, header, new, add):
    hpath = os.path.join(ROOT, 'include', header)
    old = open(hpath).read()
    if add and KEEP:
        return False, 'needs new fields ' + ' '.join(d for _, d in add.values())
    try:
        if add:
            write(hpath, at.insert_fields(old, tname, add))
        ok, why = at.compare(name, new, flags)
        if not ok and re.search('0339|0148|0147|0159', why):
            less = only_used(name, new)
            if less != new:
                new = less
                ok, why = at.compare(name, new, flags)
    except KeyError as e:
        ok, why = False, 'header: %s' % e
    if ok:
        for cast in (r'\(\((?:char|int|void) \*\)(&[\w.>\[\]-]+)\)', r'\(\*\((?:int|void \*|unsigned char) \*\)&([\w.>\[\]-]+)\)'):
            tidy = re.sub(cast, r'\1', new)
            if tidy != new and at.compare(name, tidy, flags)[0]:
                new = tidy
        write(path, new)
        at.HEADERS.clear()
        return True, ''
    if add:
        write(hpath, old)
    return False, why


def unify(text, ptype, tname, ctx):
    """Replace private member types of ptype by the types the shared struct has at the same offsets."""
    lay_h = Layout(ctx)
    for _ in range(12):
        lay_file, mine = Layout(ctx + text), Layout(text).bodies
        for fname, off, s, kind, dims in lay_file.layout(ptype)[0]:
            if kind[0] != 'struct' or kind[1] not in mine:
                continue
            hit = top_at(lay_h, tname, off)
            if not hit or hit[1][0] != 'struct' or hit[1][1] == kind[1] or hit[1][1] in mine:
                continue
            q, h = kind[1], hit[1][1]
            if lay_h.layout(h)[1] != s and lay_h.layout(h)[1] - s not in range(0, 4):
                continue
            meth = methods_of(mine[q][0])
            if re.search(r'\b(?!%s\b)\w+\s*\(' % re.escape(q), re.sub(r'\{.*?\}', '', re.sub(r':[^{]*', '', meth), flags=re.S)):
                continue
            theirs = {(o, z): f for f, o, z, k, d in lay_h.layout(h)[0] if not f.startswith('pad')}
            ren = {f: theirs[o, z] for f, o, z, k, d in lay_file.layout(q)[0] if theirs.get((o, z), f) != f}
            new = text
            if ren:
                new, note = rename_private.rename(new, q, ren)
                if note and not note.startswith('no '):
                    continue
            a, b = Layout(new).bodies[q][1:]
            new = new[:a] + new[b:]
            new = re.sub(r'\bstruct\s+%s\s*;[ \t]*\n?' % re.escape(q), '', new)
            new = re.sub(r'\b(?:struct\s+)?%s\b' % re.escape(q), h, new)
            text = new.lstrip('\n')
            break
        else:
            return text
    return text


def with_unify(text, ptype, tname, header, ctx):
    new = unify(text, ptype, tname, ctx)
    if new == text:
        return None
    return at.rewrite(new, ptype, tname, header, ctx)


def with_unify_view(text, ptype, tname, header, ctx):
    new = unify(text, ptype, tname, ctx)
    if new == text:
        return None
    return with_view(new, ptype, tname, header, ctx)


def only_used(name, text):
    """Replace funcs.h and protos.h by the prototypes the source needs, without the one of its own function."""
    out = text
    for h in ('game/funcs.h', 'game/protos.h'):
        inc = '#include "%s"\n' % h
        if inc not in out:
            continue
        body = out.replace(inc, '')
        lines = []
        for l in open(os.path.join(ROOT, 'include', h)).read().split('\n'):
            m = re.match(r'^[A-Za-z][\w ]*[\s*]+(\w+)\(.*\);$', l)
            if m and m.group(1) != name and re.search(r'\b%s\b' % m.group(1), body) and not re.search(r'^[^\n=]*\b%s\s*\([^)]*\)\s*;' % m.group(1), body, re.M):
                lines.append(l)
        block = ''.join(l + '\n' for l in lines)
        cpp = '#ifdef __cplusplus' in body or 'extern "C"' in body or PATHS.get(name, '').endswith('.cpp')
        out = out.replace(inc, 'extern "C" {\n%s}\n' % block if cpp and block else block)
    return out


def absorb(text, olds):
    """Put the contents of superseded headers into the source, so that their structs count as private."""
    for h in olds:
        inc = '#include "%s"\n' % h
        if inc in text:
            body = open(os.path.join(ROOT, 'include', h)).read()
            body = re.sub(r'^#(?:ifndef|define) \w+_H\b.*\n', '', body, flags=re.M)
            body = re.sub(r'\n#endif\s*$', '\n', body)
            for i in re.findall(r'^#include .*\n', body, re.M):
                body = body.replace(i, '' if i in text else i)
            text = text.replace(inc, body)
    return text


def convert(path, flags, tname, header, prefixes, globs, olds=()):
    name = os.path.splitext(os.path.basename(path))[0]
    PATHS[name] = path
    done, why = 0, []
    for _ in range(4):
        text = absorb(open(path).read(), olds)
        if header not in text:
            text = decollide(text, header)
        ctx = at.header_ctx()
        hit = False
        for ptype in private_types(text, prefixes, globs):
            body = Layout(text).bodies[ptype][0]
            hnames = {f[0] for f in Layout(ctx).layout(tname)[0] if f[3][0] == 'p'}
            for plan in (PLAN, plan_cast):
                for make in (with_unify, at.rewrite, with_unify_view, with_view):
                    at.plan = plan
                    try:
                        res = make(text, ptype, tname, header, ctx)
                    except (KeyError, SyntaxError, NameError, ZeroDivisionError, RecursionError, StopIteration) as e:
                        why.append('%s: %s' % (ptype, e.args[0] if e.args else e))
                        continue
                    if not res:
                        continue
                    new, ren, add = res
                    for t in dict.fromkeys([new, at.cast_pointers(new, body, ren, hnames)]):
                        hit, w = attempt(path, name, flags, tname, header, t, add)
                        if hit:
                            break
                    if hit:
                        break
                    why.append('%s: %s' % (ptype, w))
                if hit:
                    break
            if hit:
                done += 1
                break
        if not hit:
            break
        why = []
    if not done:
        text = open(path).read()
        if any(name.startswith(p) for p in prefixes):
            for new, add in raw_texts(name, text, tname, header, Layout(at.header_ctx())):
                if new is None:
                    why.append('raw: ' + add)
                    continue
                loose = new
                for fn in set(re.findall(r'\b(\w+)\(\s*\(\(char \*\)&', new)):
                    loose = re.sub(r'(\b%s\s*\(\s*)int\b(?=\s*[,)])' % fn, r'\1void *', loose)
                for t in dict.fromkeys((new, loose, new.replace('#include "game/protos.h"\n', ''), new.replace('((char *)&', '((int)&'))):
                    ok, w = attempt(path, name, flags, tname, header, t, add)
                    if ok:
                        return 'changed (offsets)'
                why.append('raw: ' + w)
    if done:
        return 'changed' + (' but: ' + '; '.join(why) if why else '')
    return 'skip: ' + '; '.join(dict.fromkeys(why)) if why else ''


def one(job):
    path, flags, prefix, globs, private, tname, header = job
    FORCED[:] = private
    KEEP[:] = [1]
    try:
        return path, tname, convert(os.path.join(ROOT, path), flags, tname, header, prefix, globs)
    except Exception as e:
        return path, tname, 'skip: %s %s' % (type(e).__name__, e)


def many(listing, lo, hi):
    """One line per class: HEADER TYPE PREFIX GLOBAL. Headers stay as they are, so the sources are independent."""
    rows, jobs = matches.load(), []
    for line in open(listing):
        h, tname, prefix, *globs = line.split()
        for p in sorted(rows):
            if lo <= rows[p][0] < hi and p.count('/') == 1 and os.path.basename(p).startswith(prefix) and re.search(r'\bstruct\b[^;(){}]*(?:\(\([^{}]*\)\)[^;(){}]*)?\{', open(os.path.join(ROOT, p)).read()):
                jobs.append((p, matches.flagset(*rows[p][1:]), [prefix], globs, [], tname, 'game/%s.h' % h))
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for path, tname, r in ex.map(one, jobs):
            n += r.startswith('changed')
            print(path, tname, r, flush=True)
    print('%d of %d changed' % (n, len(jobs)))


def main():
    if len(sys.argv) in (3, 5) and sys.argv[1] == '--list':
        return many(sys.argv[2], *([int(x, 16) for x in sys.argv[3:]] or (0x08804000, 0x089A67AC)))
    ap = argparse.ArgumentParser()
    ap.add_argument('header')
    ap.add_argument('type')
    ap.add_argument('--prefix', action='append', default=[])
    ap.add_argument('--global', dest='globs', action='append', default=[])
    ap.add_argument('--absorb', action='append', default=[])
    ap.add_argument('--private', action='append', default=[], help='private struct to replace, instead of guessing it')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    FORCED.extend(a.private)
    adopt_vectors.start()
    rows = matches.load()
    files = a.files or [p for p in sorted(rows) if p.count('/') == 1 and os.path.basename(p).startswith(tuple(a.prefix))]
    n = 0
    for f in files:
        r = convert(os.path.join(ROOT, f), matches.flagset(*rows[f][1:]), a.type, a.header, a.prefix, a.globs, a.absorb)
        n += r.startswith('changed')
        if r:
            print(f, r)
    print('%s: %d of %d changed' % (a.type, n, len(files)))


if __name__ == '__main__':
    main()
