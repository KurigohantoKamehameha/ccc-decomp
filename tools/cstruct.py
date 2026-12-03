import re

PRIM = {
    'char': (1, 'i1'), 'signed char': (1, 'i1'), 'unsigned char': (1, 'u1'), 'bool': (1, 'u1'),
    'short': (2, 'i2'), 'signed short': (2, 'i2'), 'unsigned short': (2, 'u2'),
    'int': (4, 'i4'), 'signed int': (4, 'i4'), 'signed': (4, 'i4'), 'unsigned int': (4, 'u4'), 'unsigned': (4, 'u4'),
    'long': (4, 'i4'), 'unsigned long': (4, 'u4'), 'float': (4, 'f4'), 'double': (8, 'f8'),
    'long long': (8, 'i8'), 'unsigned long long': (8, 'u8'),
    's8': (1, 'i1'), 'u8': (1, 'u1'), 's16': (2, 'i2'), 'u16': (2, 'u2'), 's32': (4, 'i4'), 'u32': (4, 'u4'), 'f32': (4, 'f4'),
}


class Struct:
    def __init__(self, name, members, size, align, union=False):
        self.name, self.members, self.size, self.align, self.union = name, members, size, align, union

    def at(self, off):
        return [m for m in self.members if m['off'] == off]


def strip(src):
    src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    return re.sub(r'//[^\n]*', '', src)


def evaluate(expr):
    expr = expr.strip()
    if not expr:
        return 0
    if not re.match(r'^[0-9A-Fa-fxX+\-*/() ]+$', expr):
        raise ValueError(expr)
    return int(eval(expr.replace('/', '//')))


def split_top(body, sep=';'):
    out, depth, cur = [], 0, ''
    for ch in body:
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        if ch == sep and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return out


class Env:
    def __init__(self):
        self.types = {}

    def typeinfo(self, t):
        t = re.sub(r'\b(const|volatile|struct|union)\b', ' ', t)
        t = ' '.join(t.split())
        if t in PRIM:
            s, k = PRIM[t]
            return s, min(s, 4), k, None
        if t in self.types:
            st = self.types[t]
            return st.size, st.align, 'struct', st
        raise KeyError(t)

    def parse_body(self, name, body, union=False):
        members, off, align = [], 0, 1
        for decl in split_top(body):
            decl = decl.strip()
            if not decl:
                continue
            if ':' in decl and '::' not in decl:
                raise ValueError('bitfield')
            if '(' in decl:
                if re.search(r'\)\s*(const)?\s*$', decl) or '{' in decl:
                    continue
                raise ValueError('fnptr')
            m = re.match(r'^(struct|union)\s*(\w*)\s*\{(.*)\}\s*(.*)$', decl, re.S)
            if m:
                inner = self.parse_body(m.group(2) or None, m.group(3), m.group(1) == 'union')
                if m.group(2):
                    self.types[m.group(2)] = inner
                base, declarators = inner, m.group(4)
                bsize, balign, bkind, bst = inner.size, inner.align, 'struct', inner
            else:
                d0 = re.sub(r'\b(const|volatile)\s+', '', decl)
                tname = None
                for p in sorted(PRIM, key=len, reverse=True):
                    if re.match(r'^%s\b' % re.escape(p), d0):
                        tname = p
                        break
                if tname is None:
                    m = re.match(r'^((?:struct|union)\s+)?\w+', d0)
                    if not m:
                        raise ValueError(decl)
                    tname = m.group(0)
                declarators = d0[len(tname):]
                bsize, balign, bkind, bst = None, None, None, None
                try:
                    bsize, balign, bkind, bst = self.typeinfo(tname)
                except KeyError:
                    if '*' not in declarators:
                        raise
            for d in split_top(declarators, ','):
                d = d.strip()
                if not d:
                    continue
                ptr = d.count('*')
                dm = re.match(r'^\**\s*(\w+)((?:\s*\[[^\]]*\])*)$', d)
                if not dm:
                    raise ValueError(d)
                mname, dims = dm.group(1), re.findall(r'\[([^\]]*)\]', dm.group(2))
                if ptr:
                    size, al, kind, st = 4, 4, 'ptr', None
                else:
                    size, al, kind, st = bsize, balign, bkind, bst
                count = 1
                for x in dims:
                    count *= evaluate(x)
                total = size * count
                if union:
                    moff = 0
                else:
                    off = (off + al - 1) // al * al
                    moff = off
                    off += total
                members.append({'name': mname, 'off': moff, 'size': size, 'count': count, 'dims': dims, 'kind': kind, 'struct': st})
                align = max(align, al)
        size = max([m['size'] * m['count'] for m in members] or [0]) if union else off
        size = (size + align - 1) // align * align
        return Struct(name, members, size, align, union)

    def parse(self, src):
        src = strip(src)
        for m in re.finditer(r'(typedef\s+)?(struct|union)\s+(\w+)\s*\{', src):
            start = m.end()
            depth, i = 1, start
            while depth and i < len(src):
                if src[i] == '{':
                    depth += 1
                elif src[i] == '}':
                    depth -= 1
                i += 1
            body = src[start:i - 1]
            try:
                st = self.parse_body(m.group(3), body, m.group(2) == 'union')
            except (ValueError, KeyError, SyntaxError):
                continue
            self.types[m.group(3)] = st
            tail = re.match(r'\s*(\w+)\s*;', src[i:])
            if m.group(1) and tail:
                self.types[tail.group(1)] = st
        for m in re.finditer(r'typedef\s+([\w\s]+?)\s+(\w+)\s*;', src):
            try:
                s, a, k, st = self.typeinfo(m.group(1))
            except KeyError:
                continue
            if st:
                self.types[m.group(2)] = st
        return self
