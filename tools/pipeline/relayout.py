"""Move struct fields of a template source to the offsets a look-alike target uses.

used by tools/fromtemplate.py --relayout. offset_pairs() aligns the two functions' load/store instructions and
pairs their memory offsets; relayout() parses the source's struct definitions (plain C/C++ members, padding
arrays like `char p[0x98 - 0x10]`), moves every named field whose offset changed, and rebuilds the padding.
Structs it cannot parse, or where moved fields would overlap, are left as they are."""
import difflib
import re

SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1, 'short': 2, 'unsigned short': 2,
         'int': 4, 'unsigned int': 4, 'unsigned': 4, 'long': 4, 'unsigned long': 4, 'float': 4,
         'long long': 8, 'unsigned long long': 8, 'double': 8}
MEMOPS = ('lb', 'lbu', 'lh', 'lhu', 'lw', 'lwc1', 'sb', 'sh', 'sw', 'swc1')


def offset_pairs(a, b):
    sm = difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], autojunk=False)
    pairs = {}
    bad = set()
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag not in ('equal', 'replace') or (i2 - i1) != (j2 - j1):
            continue
        for (ao, aa), (bo, ba) in zip(a[i1:i2], b[j1:j2]):
            if ao != bo or ao not in MEMOPS:
                continue
            ma = re.search(r',\s*(-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\w+)\)', aa)
            mb = re.search(r',\s*(-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\w+)\)', ba)
            if not ma or not mb or ma.group(2) == 'sp' or mb.group(2) == 'sp':
                continue
            x, y = int(ma.group(1), 0), int(mb.group(1), 0)
            if x in pairs and pairs[x] != y:
                bad.add(x)
            pairs.setdefault(x, y)
    for x in bad:
        pairs.pop(x, None)
    return pairs


def ev(expr):
    if not re.fullmatch(r'[\s0-9a-fA-FxX+\-*()]+', expr):
        return None
    try:
        return int(eval(expr, {'__builtins__': {}}))
    except Exception:
        return None


def parse_members(body, known):
    out = []
    off = 0
    for raw in body.split(';'):
        d = raw.strip()
        if not d:
            continue
        if '(' in d or d.startswith('virtual') or d.startswith('typedef') or '{' in d or '}' in d:
            return None
        m = re.match(r'^((?:unsigned |signed |const |volatile )*(?:struct |union )?[A-Za-z_]\w*(?: (?:int|char|short|long))?)\s*(.*)$', d)
        if not m:
            return None
        base, decls = m.group(1).strip(), m.group(2)
        for dec in [x.strip() for x in decls.split(',')]:
            dm = re.match(r'^(\**)\s*([A-Za-z_]\w*)\s*(?:\[([^\]]+)\])?\s*(?::\s*\d+)?$', dec)
            if not dm or ':' in dec:
                return None
            ptr, name, arr = dm.group(1), dm.group(2), dm.group(3)
            if ptr:
                size = align = 4
            else:
                b = re.sub(r'^(const |volatile )+', '', base)
                if b in SIZES:
                    size = align = SIZES[b]
                elif b.replace('struct ', '') in known:
                    size, align = known[b.replace('struct ', '')]
                else:
                    return None
            count = 1
            if arr is not None:
                count = ev(arr)
                if count is None:
                    return None
            off = (off + align - 1) // align * align
            out.append({'name': name, 'base': base, 'ptr': ptr, 'arr': arr, 'off': off, 'size': size * count,
                        'align': align, 'pad': arr is not None and base in ('char', 'unsigned char') and not ptr and re.match(r'^(p|q|r|s|t|u|v|pad|gap)\w*$', name)})
            off += size * count
    return out


def relayout(text, pairs):
    known = {}
    changed = False

    def struct_sub(m):
        nonlocal changed
        name, body = m.group(2), m.group(3)
        mem = parse_members(body, known)
        if mem is None:
            return m.group(0)
        end = max([x['off'] + x['size'] for x in mem] or [0])
        al = max([x['align'] for x in mem] or [1])
        known[name] = ((end + al - 1) // al * al, al)
        fields = [x for x in mem if not x['pad']]
        moved = False
        new = []
        for f in fields:
            no = pairs.get(f['off'], f['off'])
            if no != f['off']:
                moved = True
            new.append((no, f))
        if not moved:
            return m.group(0)
        new.sort(key=lambda t: t[0])
        parts, pos, k = [], 0, 0
        for no, f in new:
            if no < pos or no % f['align']:
                return m.group(0)
            if no > pos:
                parts.append('char pad%X[0x%X]' % (pos, no - pos))
            decl = '%s %s%s' % (f['base'], f['ptr'], f['name'])
            if f['arr'] is not None:
                decl += '[%s]' % f['arr']
            parts.append(decl)
            pos = no + f['size']
        changed = True
        known[name] = ((pos + al - 1) // al * al, al)
        return '%s%s { %s; };' % (m.group(1), name, '; '.join(parts))

    out = re.sub(r'((?:typedef )?struct )(\w+)\s*\{([^{}]*)\};', struct_sub, text)
    return out if changed else None
