import os
import re
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches

PRIM = {'void', 'char', 'signed char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned int', 'unsigned',
        'long', 'unsigned long', 'float', 'double', 'long long', 'unsigned long long', 'bool',
        's8', 'u8', 's16', 'u16', 's32', 'u32', 'f32'}
NORM = {'s8': 'signed char', 'u8': 'unsigned char', 's16': 'short', 'u16': 'unsigned short', 's32': 'int', 'u32': 'unsigned int',
        'f32': 'float', 'unsigned': 'unsigned int', 'long': 'int', 'unsigned long': 'unsigned int', 'bool': 'unsigned char'}
DECL = re.compile(r'^(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?(?:inline\s+)?([\w\s\*]+?)\s*\b(\w+)\s*\(([^;{}()]*)\)\s*(;|\{|$)', re.M)


def norm_type(t, keep):
    t = re.sub(r'\b(const|volatile|struct|union|extern|register)\b', ' ', t)
    t = ' '.join(t.replace('*', ' * ').split())
    stars = t.count('*')
    base = t.replace('*', '').strip()
    base = re.sub(r'\s+\w+$', '', base) if base not in PRIM and ' ' in base and base.rsplit(' ', 1)[0] in PRIM | set(keep) else base
    if base not in PRIM and base not in keep:
        if stars == 0:
            return None
        base, stars = 'void', 1
    base = NORM.get(base, base)
    return base + (' ' + '*' * stars if stars else '')


def params(plist, keep):
    plist = plist.strip()
    if plist == 'void':
        return ['void']
    if plist == '':
        return None
    out = []
    for p in plist.split(','):
        p = p.strip()
        if p == '...':
            out.append('...')
            continue
        p = re.sub(r'\[[^\]]*\]$', '*', p)
        m = re.match(r'^(.*?[\s\*])(\w+)$', p)
        t = m.group(1) if m and m.group(1).strip() and m.group(1).strip() not in ('unsigned', 'signed') or (m and m.group(1).strip() in PRIM and m.group(2) not in PRIM) else p
        if m and (m.group(1).strip() + ' ' + m.group(2)) in PRIM:
            t = p
        n = norm_type(t, keep)
        if n is None:
            return None
        out.append(n)
    return out


def harvest(keep=()):
    rows = matches.load()
    defs, decls = {}, defaultdict(Counter)
    for path in rows:
        src = open(path).read()
        stem = os.path.splitext(os.path.basename(path))[0]
        for m in DECL.finditer(src):
            ret, name, plist, end = m.groups()
            if ret.strip() in ('return', 'else', 'if', 'while', 'typedef') or name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
                continue
            r = norm_type(ret, keep)
            ps = params(plist, keep)
            if r is None or ps is None:
                continue
            sig = (r, tuple(ps))
            if name == stem and end == '{':
                defs[name] = sig
            elif end == ';':
                decls[name][sig] += 1
    out = {}
    for name in set(defs) | set(decls):
        if name in defs:
            out[name] = defs[name]
        else:
            out[name] = decls[name].most_common(1)[0][0]
    return out


def render(sigs, names):
    lines = []
    for n in sorted(names):
        r, ps = sigs[n]
        lines.append('%s %s(%s);' % (r, n, ', '.join(ps)))
    return '\n'.join(lines)


if __name__ == '__main__':
    sigs = harvest()
    named = [n for n in sigs if not re.match(r'(func|D)_[0-9A-F]{8}$', n) and n not in ('main',)]
    print(len(sigs), len(named))
    print(render(sigs, named[:40]))
