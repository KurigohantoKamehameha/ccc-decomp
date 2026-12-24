#!/usr/bin/env python3
"""Move sources from a private copy of a global's struct to the shared header.

For each source that uses GLOBAL without including HEADER:
- the private struct of GLOBAL (the type of its extern declaration, defined in the
  file) is laid out with a small C layout calculator;
- every `GLOBAL.field` (and `GLOBAL.field[...]`) is rewritten to the header's field at
  the same offset and size, and `M2C_FIELD(&GLOBAL, T *, off)` to `GLOBAL.field`;
- the extern declaration (and the private struct, when nothing else uses it) is
  removed and `#include "HEADER"` is added.
Files that use the private type in any other way are skipped. The caller verifies the
rewritten files (tools/verify_changed.py) and reverts those that no longer match.

  python3 tools/adopt_header.py g_Save game/save.h Save [--dry]
Prints one line per file: changed, skipped (reason).
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PRIM = {'char': (1, 'i'), 'signed char': (1, 'i'), 'unsigned char': (1, 'u'), 's8': (1, 'i'), 'u8': (1, 'u'),
        'bool': (1, 'u'), 'ActorColor': (4, 'i'), 'LayoutColor': (4, 'i'), 'ColorValue': (4, 'i'),
        'short': (2, 'i'), 'signed short': (2, 'i'), 'unsigned short': (2, 'u'), 's16': (2, 'i'), 'u16': (2, 'u'),
        'int': (4, 'i'), 'signed int': (4, 'i'), 'unsigned int': (4, 'u'), 'unsigned': (4, 'u'), 's32': (4, 'i'),
        'u32': (4, 'u'), 'long': (4, 'i'), 'unsigned long': (4, 'u'), 'float': (4, 'f'), 'f32': (4, 'f'),
        'long long': (8, 'i'), 'unsigned long long': (8, 'u'), 's64': (8, 'i'), 'u64': (8, 'u'), 'double': (8, 'f'),
        'M2C_UNK': (4, 'i'), 'undefined4': (4, 'i'), 'uint': (4, 'u'), 'undefined1': (1, 'u'), 'undefined2': (2, 'u')}


def num(s):
    s = s.strip()
    while s.startswith('(') and s.endswith(')'):
        s = s[1:-1].strip()
    return int(eval(s, {}, {}))


class Body(tuple):
    align = 1


def strip_methods(body):
    """Drop member functions, so that only the data members are left."""
    out, i, start = [], 0, 0
    while i < len(body):
        ch = body[i]
        if ch == ';':
            out.append(body[start:i + 1])
            start = i + 1
        elif ch == '(' and '__attribute__' not in body[start:i] and 'UNIT_LIST' not in body[start:i]:
            if re.match(r'\(\s*\*', body[i:]):
                i += 1
                while i < len(body) and body[i] != ';':
                    i += 1
                continue
            while i < len(body) and body[i] not in '{;':
                i += 1
            if i < len(body) and body[i] == '{':
                depth = 1
                while depth and i + 1 < len(body):
                    i += 1
                    depth += {'{': 1, '}': -1}.get(body[i], 0)
            start = i + 1
        elif ch == '{':
            depth = 1
            while depth and i + 1 < len(body):
                i += 1
                depth += {'{': 1, '}': -1}.get(body[i], 0)
        i += 1
    out.append(body[start:])
    return ''.join(out)


def struct_bodies(text):
    out = {}
    for m in re.finditer(r'(?:typedef\s+)?(?:struct\s+(?:__attribute__\(\(\s*(aligned)\s*\(16\)\s*\)\)\s*)?(\w+)?\s*(?::\s*(?:public\s+)?(?P<base>\w+)\s*)?\{|TASK_BEGIN\((\w+)\))', text):
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        body = ('char padTask[0x44]; void *vt;\n' if m.group(4) else '') + text[m.end():i - 1]
        if m.group('base') and m.group('base') in out:
            body = out[m.group('base')][0] + '\n' + body
        tail = re.match(r'\s*(?:__attribute__\(\(\s*(aligned)\s*\(16\)\s*\)\)\s*)?(\w+)?\s*;', text[i:])
        aligned = m.group(1) or tail and tail.group(1)
        names = [n for n in (m.group(2) or m.group(4), tail.group(2) if tail and m.group(0).startswith('typedef') else None) if n]
        for n in names:
            if n in out and out[n].align == 16 and not aligned:
                continue
            out[n] = Body((body, m.start(), i + (tail.end() if tail else 0)))
            out[n].align = 16 if aligned else out[m.group('base')].align if m.group('base') in out else 1
    return out


class Layout:
    def __init__(self, text):
        self.bodies = struct_bodies(text)
        self.alias = {}
        for a, b in re.findall(r'^typedef (\w+) (\w+);', text, re.M):
            self.alias.setdefault(b, a)
        self.cache = {}

    def size_align(self, t):
        t = ' '.join(t.replace('const', '').replace('volatile', '').split())
        if t.endswith('*'):
            return 4, 4, ('p', None)
        t = re.sub(r'^struct\s+', '', t)
        if t in PRIM:
            s = PRIM[t][0]
            return s, s, ('prim', t)
        if t in self.bodies:
            fields, size, align = self.layout(t)
            return size, align, ('struct', t)
        if t in self.alias:
            return self.size_align(self.alias[t])
        raise KeyError(t)

    def layout(self, name):
        """Fields as (name, offset, size, kind, dims); an anonymous union counts as its first member."""
        if name in self.cache:
            return self.cache[name]
        body = self.bodies[name][0]
        body = re.sub(r'/\*.*?\*/|//[^\n]*|^[ \t]*#[^\n]*', '', body, flags=re.S | re.M)
        body = re.sub(r'\w[\w \t]*[\s*]\(\s*\*\s*(\w+)((?:\[\w+\])*)\s*\)\s*\([^)]*\)\s*;', r'void *\1\2;', body)
        if '(' in body and 'UNIT_LIST' not in body:
            body = strip_methods(body)
        body = body.replace('BATTLE_UNITS;', 'BattleUnit *units[4];')
        body = re.sub(r'\bUNIT_LIST\(\w+, (\w+)\)', r'int \1', body)
        body = re.sub(r'\bunion\s*\{([^{};]*);[^{}]*\}\s*;', r'\1;', body)
        fields, off, align = [], 0, self.bodies[name].align
        for decl in [d.strip() for d in body.split(';') if d.strip()]:
            if '(' in decl or '{' in decl:
                raise KeyError('complex member')
            m = re.match(r'^(.*?)([\w\s\*]*?)$', decl)
            parts = [p.strip() for p in decl.split(',')]
            first = re.match(r'^((?:const |struct )*(?:(?:unsigned|signed)(?: (?:char|short|int|long long|long))?|\w+(?: long)?))\b\s*(.*)$', parts[0])
            base = first.group(1)
            items = [first.group(2)] + parts[1:]
            for it in items:
                head = it.split('[', 1)[0]
                ptr = head.count('*')
                it = (head.replace('*', '') + ('[' + it.split('[', 1)[1] if '[' in it else '')).strip()
                mm = re.match(r'^(\w+)((?:\[[^\]]+\])*)$', it)
                if not mm:
                    raise KeyError('member ' + it)
                fname, dims = mm.group(1), [num(d) for d in re.findall(r'\[([^\]]+)\]', mm.group(2))]
                s, a, kind = self.size_align(base + ' *' * ptr)
                off = (off + a - 1) // a * a
                n = 1
                for d in dims:
                    n *= d
                fields.append((fname, off, s, kind, dims))
                off += s * n
                align = max(align, a)
        size = (off + align - 1) // align * align
        self.cache[name] = (fields, size, align)
        return self.cache[name]

    def leaves(self, name, base=0, path=''):
        fields, _, _ = self.layout(name)
        for fname, off, s, kind, dims in fields:
            n = 1
            for d in dims:
                n *= d
            for k in range(n):
                idx = ''
                if dims:
                    rem, ix = k, []
                    for d in reversed(dims):
                        ix.append(rem % d)
                        rem //= d
                    idx = ''.join('[%d]' % i for i in reversed(ix))
                p = path + fname + idx
                o = base + off + k * s
                if kind[0] == 'struct':
                    yield from self.leaves(kind[1], o, p + '.')
                else:
                    yield o, s, kind, p
                if n > 64 and k == 0 and kind[0] != 'struct':
                    pass


def canon_map(header_text, tname):
    lay = Layout(header_text)
    out = {}
    for o, s, kind, p in lay.leaves(tname):
        out.setdefault((o, s), (p, kind))
    return out


LOOSE = False


def ptype(kind):
    if kind[0] == 'p':
        return 'p'
    k = PRIM[kind[1]][1]
    return 'i' if LOOSE and k == 'u' else k


HTEXT = ''


def adopt(path, glob, header, tname, cmap, dry):
    text = open(path).read()
    if '#include "%s"' % header in text:
        return 'has header'
    ext = re.search(r'^[ \t]*extern\s+(?:"C"\s+)?(?:struct\s+)?(\w+)\s+%s\s*;[ \t]*\n' % re.escape(glob), text, re.M)
    if not ext:
        if re.search(r'extern\s+"C"\s*\{', text):
            return 'skip: extern block'
        return 'skip: no simple extern'
    ptypen = ext.group(1)
    new = text
    lay = Layout(text)
    priv = {}
    hdr_names = set(re.findall(r'\}\s*(\w+)\s*;', HTEXT)) | set(re.findall(r'struct\s+(\w+)\s*\{', HTEXT))
    hdr_globals = set(re.findall(r'extern\s+\w+\s+(\w+)\s*;', HTEXT)) - {glob}
    clash = [n for n in hdr_names if n != ptypen and n in lay.bodies]
    clash += [g for g in hdr_globals if re.search(r'extern[^;\n]*\b%s\s*;' % g, text)]
    if clash:
        return 'skip: clash %s' % ','.join(sorted(clash))
    local = ptypen in lay.bodies
    if local:
        try:
            for o, s, kind, p in lay.leaves(ptypen):
                priv[p] = (o, s, kind)
        except KeyError as e:
            return 'skip: layout %s' % e
        others = len(re.findall(r'\b%s\b' % re.escape(ptypen), text)) - len(re.findall(r'(?:struct\s+%s\s*\{|\}\s*%s\s*;|struct\s+%s\s*;|\b%s\s+%s\b)' % ((re.escape(ptypen),) * 4 + (re.escape(glob),)), text))
        if others > 0:
            return 'skip: type used elsewhere'

    def dot(m):
        field = m.group(1)
        sub = m.group(2) or ''
        key = field + sub.replace(' ', '')
        if not local:
            return m.group(0)
        hit = priv.get(key) or priv.get(field + '[0]' * sub.count('[')) if not sub else priv.get(key)
        if not hit and sub:
            idx = re.findall(r'\[\s*(\d+)\s*\]', sub)
            if len(idx) == sub.count('['):
                hit = priv.get(field + ''.join('[%s]' % i for i in idx))
        if not hit:
            hit = priv.get(field)
            if not hit or sub:
                raise KeyError('field ' + key)
        o, s, kind = hit
        c = cmap.get((o, s))
        if not c or ptype(c[1]) != ptype(kind):
            raise KeyError('no canon at 0x%X/%d' % (o, s))
        return '%s.%s' % (glob, c[0])

    def m2c(m):
        t, off = m.group(1).strip(), num(m.group(2))
        t = t.rstrip('*').strip()
        if t not in PRIM:
            raise KeyError('m2c type ' + t)
        s, k = PRIM[t]
        c = cmap.get((off, s))
        if not c or ptype(c[1]) != ('i' if LOOSE and k == 'u' else k):
            raise KeyError('no canon at 0x%X/%d' % (off, s))
        return '%s.%s' % (glob, c[0])

    try:
        new = re.sub(r'M2C_FIELD\(\s*&%s\s*,\s*([\w\s]+\*)\s*,\s*([^)]+)\)' % re.escape(glob), m2c, new)
        if local:
            new = re.sub(r'\b%s\.(\w+)((?:\s*\[[^\]]+\])*)' % re.escape(glob), dot, new)
    except (KeyError, SyntaxError, NameError) as e:
        return 'skip: %s' % e
    if re.search(r'\b%s\b(?!\s*\.)' % re.escape(glob), re.sub(r'^[ \t]*extern[^\n]*\b%s\s*;' % re.escape(glob), '', new, flags=re.M)):
        return 'skip: non-field use'
    new = new.replace(ext.group(0), '', 1)
    if local:
        _, a, b = lay.bodies[ptypen]
        segment = text[a:b]
        if segment in new and len(re.findall(r'\b%s\b' % re.escape(ptypen), new.replace(segment, ''))) == 0:
            new = new.replace(segment, '', 1)
    new = '#include "%s"\n' % header + new
    if not dry:
        open(path, 'w').write(new)
    return 'changed'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('glob')
    ap.add_argument('header')
    ap.add_argument('tname')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--loose', action='store_true', help='accept a signed/unsigned difference (verify!)')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    global LOOSE
    LOOSE = a.loose
    global HTEXT
    htext = HTEXT = open(os.path.join(ROOT, 'include', a.header)).read()
    cmap = canon_map(htext, a.tname)
    files = a.files or [os.path.join('src', f) for f in sorted(os.listdir(os.path.join(ROOT, 'src')))
                        if f.endswith(('.c', '.cpp'))]
    for f in files:
        p = os.path.join(ROOT, f)
        if not os.path.isfile(p) or not re.search(r'\b%s\b' % re.escape(a.glob), open(p).read()):
            continue
        print(f, adopt(p, a.glob, a.header, a.tname, cmap, a.dry))


if __name__ == '__main__':
    main()
