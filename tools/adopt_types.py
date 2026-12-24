#!/usr/bin/env python3
"""Replace private struct copies of shared types with the shared header type.

A struct defined in a source is taken to be shared type T when a pointer to it is the
first parameter of a function of T's class (Actor_*, Layout_*, ...): in a prototype, a
definition or a call. It is replaced when every field it has lines up with T's layout
(same offset, size and float/integer kind); fields T does not name yet, but that fall
in one of T's char pad gaps, are added to the header as fXXX. The source's member
accesses are renamed to T's fields, the private definition is removed and the header
included. Fields the source never uses are ignored, and a source is only changed when it still
compiles to the original code. Run tools/verify_changed.py on the includers of a changed header.

  python3 tools/adopt_types.py [--type Actor] [--from 08804000] [--to 088BD700] [--dry] [files...]
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import adopt_vectors
import lm
import lmrun
import matches
from adopt_header import Layout, PRIM

TYPES = {
    'Actor': ('game/actor.h', ('Actor_', 'Chara_')),
    'Layout': ('game/layout.h', ('Layout_',)),
    'Surface': ('game/panel_surface.h', ('Surface_',)),
    'Task': ('game/task.h', ('Task_',)),
    'Script': ('game/script.h', ('Script_',)),
}


def kind_of(k):
    if k[0] == 'p':
        return 'i'
    c = PRIM[k[1]][1]
    return 'f' if c == 'f' else 'i'


HEADERS = []


def header_ctx():
    if not HEADERS:
        HEADERS.append(read_headers())
    return HEADERS[0]


def read_headers():
    d = os.path.join(ROOT, 'include', 'game')
    return ''.join(open(os.path.join(d, f)).read() for f in sorted(os.listdir(d)) if f.endswith('.h'))


def reach(headers):
    """Text of the headers with everything they include."""
    seen, out = set(), []

    def visit(h):
        path = os.path.join(ROOT, 'include', h)
        if h in seen or not os.path.exists(path):
            return
        seen.add(h)
        body = open(path).read()
        for x in re.findall(r'#include "([^"]+)"', body):
            visit(x)
        out.append(body)
    for h in headers:
        visit(h)
    return ''.join(out)


def same_size(a, b, name):
    try:
        return a.layout(name)[1] == b.layout(name)[1]
    except KeyError:
        return False


def shared_fields(lay, tname):
    named, pads = {}, []
    fields, size, _ = lay.layout(tname)
    for fname, off, s, kind, dims in fields:
        n = 1
        for d in dims:
            n *= d
        if fname.startswith('pad') and kind[0] == 'prim' and s == 1:
            pads.append((off, off + n))
    for o, s, kind, p in lay.leaves(tname):
        if any(q.startswith('pad') for q in p.split('.')):
            continue
        named[o] = (s, kind_of(kind), p)
    return named, pads, size


def candidates(text, prefixes, bodies):
    found = {}
    pre = '|'.join(re.escape(p) for p in prefixes)
    for m in re.finditer(r'\b(?:%s)\w*\s*\(\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*\*' % pre, text):
        if m.group(1) in bodies:
            found[m.group(1)] = found.get(m.group(1), 0) + 1
    decl = {}
    for m in re.finditer(r'\b(?:struct\s+)?(\w+)\s*\*\s*(\w+)\s*[;,=)]', text):
        if m.group(1) in bodies:
            decl[m.group(2)] = m.group(1)
    for m in re.finditer(r'\b(?:%s)\w*\s*\(\s*&?\s*(\w+)\s*[,)]' % pre, text):
        if m.group(1) in decl:
            t = decl[m.group(1)]
            found[t] = found.get(t, 0) + 1
    return found


def uses(name, text):
    return re.findall(r'(?:->|\.)\s*%s\b((?:\s*\.\s*\w+|\s*\[\s*\d+\s*\])*)' % re.escape(name), text)


def plan(rest, ptype, tname, lay_file, lay_h):
    """Map every field the source uses onto the shared type: {private path: shared path}, {offset: new field}."""
    named, pads, tsize = shared_fields(lay_h, tname)
    top = {off: (fname, s, kind, dims) for fname, off, s, kind, dims in lay_h.layout(tname)[0]
           if not fname.startswith('pad')}
    fields, psize, _ = lay_file.layout(ptype)
    ren, add, whole = {}, {}, {}
    for fname, off, s, kind, dims in fields:
        tails = uses(fname, rest)
        if not tails:
            continue
        if kind[0] == 'p' and not dims:
            tails = ['']
        count = 1
        for d in dims:
            count *= d
        end = off + s * count
        if off in top:
            hn, hs, hk, hd = top[off]
            same = kind[1] == hk[1] if kind[0] == 'struct' or hk[0] == 'struct' else kind_of(kind) == kind_of(hk)
            if hs == s and same and bool(hd) == bool(dims) and (len(hd) < 2 or hd == dims):
                ren[fname] = hn
                continue
        if off in top and top[off][2][0] == 'struct' and '' in tails and (dims or kind[0] == 'struct'):
            hn = top[off][0]
            if dims and kind_of(kind) == 'i' and kind[0] == 'prim':
                whole[fname] = '(%s *)&%%s%s' % (kind[1], hn)
            elif kind[0] == 'struct' and not dims:
                whole[fname] = '*(%s *)&%%s%s' % (kind[1], hn)
            else:
                return None, 'member %s of private type %s' % (fname, kind[1])
            tails = [t for t in tails if t]
            if not tails:
                continue
        if any(a <= off and end <= b for a, b in pads) and end <= tsize:
            if kind[0] == 'struct':
                if not re.match(r'(Vec|Mat)\d+W?A?$', kind[1]):
                    return None, 'member %s of private type %s' % (fname, kind[1])
                ct = kind[1]
            else:
                ct = 'void *' if kind[0] == 'p' else kind[1]
            if off % lay_file.size_align(ct)[1]:
                return None, 'unaligned %s' % fname
            add[off] = (end - off, ct + ' f%X' % off + ''.join('[%d]' % d for d in dims) + ';')
            ren[fname] = 'f%X' % off
            continue
        leaves = {p: (o, ls, kind_of(k)) for o, ls, k, p in lay_file.leaves(ptype) if re.match(r'%s\b' % re.escape(fname), p)}
        for t in tails:
            key = fname + re.sub(r'\s+', '', t)
            hit = leaves.get(key)
            if not hit:
                return None, 'use of %s' % key
            h = named.get(hit[0])
            if h and h[:2] == hit[1:]:
                ren[key] = h[2]
            elif any(a <= hit[0] and hit[0] + hit[1] <= b for a, b in pads):
                add[hit[0]] = (hit[1], '%s f%X;' % ({'f': 'float'}.get(hit[2]) or {1: 'unsigned char', 2: 'short', 4: 'int'}[hit[1]], hit[0]))
                ren[key] = 'f%X' % hit[0]
            else:
                return None, 'field %s at 0x%X does not fit' % (key, hit[0])
    return (ren, add, whole), None


def insert_fields(text, tname, add):
    """Put new fields into the char pad arrays of a header struct; offsets do not move."""
    vectors = read_headers()
    for off in sorted(add, reverse=True):
        size, decl = add[off]
        fields = Layout(vectors + text).layout(tname)[0]
        pad = next(((n, o, d) for n, o, s, k, d in fields if n.startswith('pad') and d and o <= off and off + size <= o + d[0]), None)
        if not pad:
            raise KeyError('no pad for 0x%X' % off)
        n, o, d = pad
        out = ['    char pad%X[0x%X];' % (o, off - o)] if off > o else []
        out.append('    ' + decl)
        tail = o + d[0] - off - size
        if tail:
            out.append('    char pad%X[0x%X];' % (off + size, tail))
        at, end = Layout(text).bodies[tname][1:]
        body, k = re.subn(r'^[ \t]*char %s\[[^\]]+\];' % n, lambda m: '\n'.join(out), text[at:end], count=1, flags=re.M)
        text = text[:at] + body + text[end:]
        if not k:
            raise KeyError('pad %s not on its own line' % n)
    return text


def rewrite(text, ptype, tname, header, ctx):
    """Source text with private struct ptype replaced by tname, and the fields the header lacks."""
    bodies = Layout(text).bodies
    body, a, b = bodies[ptype]
    rest = text[:a] + text[b:]
    lay_file, lay_h = Layout(ctx + text), Layout(ctx)
    res, why = plan(rest, ptype, tname, lay_file, lay_h)
    if not res:
        raise KeyError(why)
    ren, add, whole = res
    psize, tsize = lay_file.layout(ptype)[1], lay_h.layout(tname)[1]
    byval = re.search(r'\b%s\b(?!\s*\*)' % re.escape(ptype), re.sub(r'\bstruct\s+%s\s*;' % re.escape(ptype), '', rest))
    if byval and psize != tsize:
        raise KeyError('used by value with size 0x%X != 0x%X' % (psize, tsize))
    new = rest
    known = Layout(reach([header] + re.findall(r'^#include "([^"]+)"', text, re.M))).bodies
    for n in bodies:
        if n != ptype and n in known and '(' not in bodies[n][0] and same_size(lay_file, lay_h, n):
            dup = Layout(new).bodies.get(n)
            if dup:
                new = new[:dup[1]] + new[dup[2]:].lstrip('\n')
    others = {v for t, v in re.findall(r'\b(\w+)\s*[*&]?\s*\b(\w+)\s*(?=[;,=)\[])', rest) if t in bodies and t != ptype}
    others -= {v for v in re.findall(r'\b%s\s*[*&]\s*(\w+)' % re.escape(ptype), rest)}
    for f, cast in whole.items():
        tail = '' if cast.startswith('!') else r'(?!\s*[.\[])'
        cast = cast.lstrip('!')
        new = re.sub(r'(&?)\b((?:\w+(?:\([^()]*\))?(?:\[[^\]]*\])?(?:->|\.))+)%s\b%s' % (re.escape(f), tail), lambda m: m.group(0) if re.match(r'\w+', m.group(2)).group(0) in others and m.group(2).count('->') + m.group(2).count('.') == 1
                     else m.group(1) + '(%s)' % (cast % (m.group(2) + '\x01')) if not m.group(1) or not cast.startswith('*') or re.match(r'\s*[.\[]', m.string[m.end():])
                     else '(%s)' % (cast % (m.group(2) + '\x01')).lstrip('*'), new)
    mine = set(re.findall(r'\b%s\s*[*&]\s*(\w+)' % re.escape(ptype), text))

    def chained(m):
        line = m.string[m.string.rfind('\n', 0, m.start()) + 1:m.start()]
        return line.lstrip().startswith('#include') or m.group(1) and m.string[:m.start()].endswith(('->', '.')) and m.group(1) not in mine
    keys = sorted((k for k in ren if ren[k] != k), key=len, reverse=True)
    if keys:
        pat = '|'.join(r'\s*'.join(re.escape(t) for t in re.findall(r'\w+|\W', k)) for k in keys)
        new = re.sub(r'(\w*)(\s*(?:->|\.))\s*(%s)(?!\w)' % pat, lambda m: m.group(0) if m.group(1) in others or chained(m)
                     else m.group(1) + m.group(2) + ren[re.sub(r'\s+', '', m.group(3))], new)
    new = new.replace('\x01', '')
    if ptype != tname:
        new = re.sub(r'\bstruct\s+%s\s*;[ \t]*\n?' % re.escape(ptype), '', new)
        new = re.sub(r'\b%s\b' % re.escape(ptype), tname, new)
    for fn in re.findall(r'\b(\w+)\([^;{}]*\);', re.sub(r'typedef.*?\n\}[^\n]*', '', open(os.path.join(ROOT, 'include', header)).read(), flags=re.S)):
        new = re.sub(r'^[ \t]*(?:extern\s+)?(?:"C"\s+)?(?!return\b)[\w ]+[ *]+%s\([^;{}()]*\);[ \t]*\n' % fn, '', new, flags=re.M)
    if '#include "%s"' % header not in new:
        incs = list(re.finditer(r'^#include .*\n', new, re.M))
        at = incs[-1].end() if incs else 0
        new = new[:at] + '#include "%s"\n' % header + ('' if incs else '\n') + new[at:].lstrip('\n')
    return new, ren, add


def adopt(path, flags, tname, header, prefixes, dry, ctx):
    text = open(path).read()
    bodies = Layout(text).bodies
    cands = candidates(text, prefixes, bodies)
    if tname in bodies:
        cands[tname] = 99
    if not cands:
        return 'no candidate'
    ptype = max(cands, key=cands.get)
    body = bodies[ptype][0]
    try:
        new, ren, add = rewrite(text, ptype, tname, header, ctx)
        lay_h = Layout(ctx)
    except (KeyError, SyntaxError, NameError, ZeroDivisionError) as e:
        return 'skip: %s' % (e.args[0] if e.args else e)
    hnames = {f[0] for f in lay_h.layout(tname)[0] if f[3][0] == 'p'}
    hpath = os.path.join(ROOT, 'include', header)
    old = open(hpath).read()
    try:
        if add:
            open(hpath, 'w').write(insert_fields(old, tname, add))
        name = os.path.splitext(os.path.basename(path))[0]
        ok, why = compare(name, new, flags)
        if not ok:
            cast = cast_pointers(new, body, ren, hnames)
            if cast != new:
                ok, why = compare(name, cast, flags)
                new = cast if ok else new
    except KeyError as e:
        ok, why = False, str(e)
    if not ok or dry:
        if add:
            open(hpath, 'w').write(old)
    elif add:
        HEADERS.clear()
    if not ok:
        return 'skip: %s' % why
    if not dry:
        open(path, 'w').write(new)
    return 'changed %s->%s (%d fields, %d added to header)' % (ptype, tname, len(ren), len(add))


def cast_pointers(text, body, ren, void_fields):
    """Give reads of a shared void pointer the type the private struct had."""
    for t, f in re.findall(r'((?:const\s+)?(?:struct\s+|unsigned\s+)?\w+)\s*\*\s*(\w+)\s*;', body):
        nm = ren.get(f)
        if nm and re.match(r'[\w.]+$', nm) and t != 'void':
            text = re.sub(r'\b(\w+(?:->\w+)*->%s)\b(?!\s*=[^=])' % nm, r'((%s *)\1)' % t, text)
    return text


def compare(name, text, flags):
    obj, log = lmrun.compile_src(lm.expand(text), flags, 'p')
    if not obj:
        e = re.search(r'error[^\n]*', log)
        return False, 'compile ' + (e.group(0)[:110] if e else log[-110:].replace('\n', ' '))
    return (True, '') if adopt_vectors.exact(name, text, flags) else (False, 'code differs')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--type', choices=sorted(TYPES))
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('files', nargs='*')
    ap.add_argument('--from', dest='lo', default='08804000')
    ap.add_argument('--to', dest='hi', default='089A67AC')
    a = ap.parse_args()
    adopt_vectors.start()
    rows = matches.load()
    files = a.files or [p for p, (x, _, _) in sorted(rows.items())
                        if p.count('/') == 1 and int(a.lo, 16) <= x < int(a.hi, 16)]
    for tname in ([a.type] if a.type else sorted(TYPES)):
        header, prefixes = TYPES[tname]
        for f in files:
            ctx = header_ctx()
            p = os.path.join(ROOT, f)
            if not os.path.isfile(p):
                continue
            r = adopt(p, matches.flagset(*rows[f][1:]), tname, header, prefixes, a.dry, ctx)
            if r != 'no candidate':
                print(f, tname, r)


if __name__ == '__main__':
    main()
