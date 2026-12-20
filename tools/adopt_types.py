#!/usr/bin/env python3
"""Replace private struct copies of shared types with the shared header type.

A struct defined in a source is taken to be shared type T when a pointer to it is the
first parameter of a function of T's class (Actor_*, Layout_*, ...): in a prototype, a
definition or a call. It is replaced when every field it has lines up with T's layout
(same offset, size and float/integer kind); fields T does not name yet, but that fall
in one of T's char pad gaps, are added to the header as fXXX. The source's member
accesses are renamed to T's fields, the private definition is removed and the header
included. Callers verify every changed source and every includer of a changed header
(tools/verify_changed.py) and revert failures.

  python3 tools/adopt_types.py [--type Actor] [--dry] [files...]
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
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


def header_ctx():
    d = os.path.join(ROOT, 'include', 'game')
    return ''.join(open(os.path.join(d, f)).read() for f in sorted(os.listdir(d)) if f.endswith('.h'))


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
        if p.split('[')[0].split('.')[0].startswith('pad'):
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


def plan(text, ptype, tname, lay_file, named, pads, tsize):
    leaves = list(lay_file.leaves(ptype))
    fields, psize, _ = lay_file.layout(ptype)
    if psize > tsize:
        return None, 'bigger than %s' % tname
    ren, add = {}, {}
    for fname, off, s, kind, dims in fields:
        if fname.startswith('pad') and kind[0] == 'prim' and s == 1:
            continue
        if dims or kind[0] == 'struct':
            return None, 'aggregate member %s' % fname
        k = kind_of(kind)
        if off in named:
            ns, nk, np_ = named[off]
            if ns != s or nk != k or '[' in np_:
                return None, 'field %s mismatches %s' % (fname, np_)
            ren[fname] = np_
        elif any(a <= off and off + s <= b for a, b in pads):
            if off % s:
                return None, 'unaligned %s' % fname
            nm = 'f%X' % off
            ren[fname] = nm
            add[off] = (s, ('float' if k == 'f' else {1: 'unsigned char', 2: 'short', 4: 'int'}[s]) if kind[0] != 'p' else 'void *', nm)
        else:
            return None, 'field %s at 0x%X overlaps %s' % (fname, off, tname)
    return (ren, add), None


def add_fields(header_path, tname, add):
    from typemap import fill
    fields = {off: (s, ct) for off, (s, ct, nm) in add.items()}
    text = open(header_path).read()
    if any(re.search(r'\b%s\b' % nm, text) for _, _, nm in add.values()):
        fields = {o: v for o, v in fields.items() if not re.search(r'\bf%X\b' % o, text)}
    if fields:
        fill(header_path, tname, fields)


def adopt(path, tname, header, prefixes, dry, ctx):
    text = open(path).read()
    lay_file = Layout(ctx + text)
    bodies = Layout(text).bodies
    cands = {p: n for p, n in candidates(text, prefixes, bodies).items() if p != tname}
    if not cands:
        return 'no candidate'
    ptype = max(cands, key=cands.get)
    hpath = os.path.join(ROOT, 'include', header)
    lay_h = Layout(ctx)
    try:
        named, pads, tsize = shared_fields(lay_h, tname)
        res, why = plan(text, ptype, tname, lay_file, named, pads, tsize)
    except (KeyError, SyntaxError, NameError, ZeroDivisionError) as e:
        return 'skip: layout %s' % e
    if not res:
        return 'skip: %s' % why
    ren, add = res
    _, psize, _ = lay_file.layout(ptype)
    rest = text[:bodies[ptype][1]] + text[bodies[ptype][2]:]
    byval = re.search(r'\b%s\b(?!\s*\*)' % re.escape(ptype), re.sub(r'\bstruct\s+%s\s*;' % re.escape(ptype), '', rest))
    if byval and psize != tsize:
        return 'skip: used by value with size 0x%X != 0x%X' % (psize, tsize)
    others = [b for n, b in bodies.items() if n != ptype]
    for f in ren:
        if any(re.search(r'\b%s\b' % re.escape(f), b[0]) for b in others):
            return 'skip: field name %s shared with another struct' % f
    body, a, b = bodies[ptype]
    new = text[:a] + text[b:]
    for f, nm in ren.items():
        if f != nm:
            new = re.sub(r'(->|\.)\s*%s\b' % re.escape(f), r'\g<1>' + nm, new)
    new = re.sub(r'\bstruct\s+%s\b' % re.escape(ptype), tname, new)
    new = re.sub(r'\b%s\b' % re.escape(ptype), tname, new)
    if '#include "%s"' % header not in new:
        new = '#include "%s"\n' % header + new
    if not dry:
        if add:
            add_fields(hpath, tname, add)
        open(path, 'w').write(new)
    return 'changed %s->%s (%d fields, %d added to header)' % (ptype, tname, len(ren), len(add))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--type', choices=sorted(TYPES))
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    files = a.files or [os.path.join('src', f) for f in sorted(os.listdir(os.path.join(ROOT, 'src')))
                        if f.endswith(('.c', '.cpp'))]
    for tname in ([a.type] if a.type else sorted(TYPES)):
        header, prefixes = TYPES[tname]
        for f in files:
            ctx = header_ctx()
            p = os.path.join(ROOT, f)
            if not os.path.isfile(p):
                continue
            r = adopt(p, tname, header, prefixes, a.dry, ctx)
            if r != 'no candidate':
                print(f, tname, r)


if __name__ == '__main__':
    main()
