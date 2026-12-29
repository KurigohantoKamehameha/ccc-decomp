"""Sources and headers as the C++ parser libclang sees them (pip install libclang); used by share_records.py.

A type is described as ('p', pointee), ('s', name, size, class), ('r', record name, size) or ('a', count, element);
a record as {'size', 'fields': [(name, offset, size, type)], 'header', 'methods', 'base'}.
"""
import os
import re

import clang.cindex as C

import matches

ROOT = matches.ROOT
K = C.CursorKind
T = C.TypeKind
RECORDS = (K.STRUCT_DECL, K.UNION_DECL, K.CLASS_DECL)
SIGNED = (T.CHAR_S, T.SCHAR, T.SHORT, T.INT, T.LONG, T.LONGLONG)


def place_vtables(text):
    """SNC keeps the vtable pointer where the first virtual function is declared, clang puts it first; same length."""
    out = list(text)
    for m in re.finditer(r'(?m)^(?:struct|class) \w+[^;{()]*\{', text):
        end = text.find('\n};', m.end())
        first = ':' not in m[0]
        for v in re.finditer(r'\bvirtual [^;{]*?\([^;{]*(?:;|\{)', text[m.end():max(end, m.end())]):
            a, b = m.end() + v.start(), m.end() + v.end()
            if first and v[0].endswith(';') and b - a >= 13:
                out[a:b] = 'void *vptr__;'.ljust(b - a)
                first = False
            else:
                out[a:a + 8] = ' ' * 8
    return ''.join(out)


def parse(path, text=None):
    cpp = not path.endswith('.c')
    args = ['-Iinclude', '-target', 'mipsel-none-elf', '-mabi=32', '-ferror-limit=0', '-w', '-fms-extensions', '-fno-builtin']
    args += ['-xc++', '-std=c++98', '-Wno-c++11-narrowing'] if cpp else ['-xc', '-std=gnu89', '-Wno-int-conversion']
    if cpp and text and 'virtual ' in text:
        text = place_vtables(text)
    return C.Index.create().parse(path, args, unsaved_files=[(path, text)] if text is not None else None)


def record_name(d):
    if d.is_anonymous() or 'unnamed' in d.spelling or 'anonymous' in d.spelling or not d.spelling:
        return ''
    return d.spelling


def describe(t):
    t = t.get_canonical()
    if t.kind in (T.POINTER, T.LVALUEREFERENCE):
        p = t.get_pointee().get_canonical()
        return ('p', record_name(p.get_declaration()) if p.kind == T.RECORD else p.spelling.replace('const ', ''))
    if t.kind == T.RECORD:
        return ('r', record_name(t.get_declaration()), t.get_size())
    if t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
        return ('a', max(t.element_count, 0) if t.kind == T.CONSTANTARRAY else 0, describe(t.element_type))
    if t.kind == T.MEMBERPOINTER:
        return ('m', t.spelling, t.get_size())
    size = t.get_size()
    if t.kind in (T.FLOAT, T.DOUBLE):
        return ('s', t.spelling, size, 'f')
    return ('s', t.spelling, size, 'i' if t.kind in SIGNED or t.kind == T.ENUM else 'u')


def size_of(d):
    return 4 if d[0] == 'p' else d[1] * size_of(d[2]) if d[0] == 'a' else d[2]


def fields(t, base=0):
    out = []
    d = t.get_declaration()
    for c in d.get_children():
        if c.kind == K.CXX_BASE_SPECIFIER:
            out += fields(c.type.get_canonical(), base)
    for f in t.get_fields():
        off = f.get_field_offsetof()
        if off < 0:
            continue
        at = base + off // 8
        ft = f.type.get_canonical()
        if not f.spelling and ft.kind == T.RECORD:
            out += fields(ft, at)
        else:
            out.append((f.spelling, at, f.type.get_size(), describe(f.type)))
    return out


def record(d):
    methods = [c.spelling for c in d.get_children() if c.kind in (K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR, K.CONVERSION_FUNCTION)]
    base = [record_name(c.type.get_canonical().get_declaration()) for c in d.get_children() if c.kind == K.CXX_BASE_SPECIFIER]
    return {'size': d.type.get_size(), 'fields': fields(d.type.get_canonical()), 'methods': methods, 'base': base[0] if base else ''}


def header_job(h):
    tu = parse('include/game/' + h)
    recs, glob = {}, {}

    def visit(c):
        for x in c.get_children():
            if c.kind == K.TRANSLATION_UNIT and not (x.location.file and x.location.file.name.endswith('game/' + h)):
                continue
            if x.kind == K.LINKAGE_SPEC or x.kind == K.UNEXPOSED_DECL:
                visit(x)
            elif x.kind in RECORDS and x.is_definition() and record_name(x):
                recs[record_name(x)] = dict(record(x), header='game/' + h)
            elif x.kind == K.TYPEDEF_DECL:
                t = x.type.get_canonical()
                if t.kind == T.RECORD and t.get_size() > 0 and record_name(t.get_declaration()) in ('', x.spelling):
                    recs[x.spelling] = dict(record(t.get_declaration()), header='game/' + h)
            elif x.kind == K.VAR_DECL:
                glob[x.spelling] = ('game/' + h, describe(x.type))
    visit(tu.cursor)
    return recs, glob


def headers(pool):
    """(record name -> record, global name -> (header, type)) over include/game."""
    recs, glob = {}, {}
    for r, g in pool.map(header_job, sorted(os.listdir(ROOT + '/include/game')), chunksize=8):
        recs.update(r)
        glob.update(g)
    return recs, glob
