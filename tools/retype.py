import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cstruct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def scalar_path(st, off, size, kind):
    for m in st.members:
        if m['name'].startswith('pad'):
            continue
        rel = off - m['off']
        if rel < 0 or rel >= m['size'] * m['count']:
            continue
        idx, inner = divmod(rel, m['size'])
        sub = '[%d]' % idx if m['count'] > 1 or m['dims'] else ''
        if m['kind'] == 'struct':
            p = scalar_path(m['struct'], inner, size, kind)
            if p is not None:
                return '.' + m['name'] + sub + p
        elif inner == 0 and m['size'] == size and m['kind'] == kind:
            return '.' + m['name'] + sub
    return None


def member_at(st, off, size, count, kind, sub):
    for m in st.members:
        if m['off'] == off and m['size'] == size and m['count'] == count and not m['name'].startswith('pad'):
            if kind == 'struct' and m['kind'] == 'struct' and m['struct'].size == sub.size:
                return m
            if kind == m['kind']:
                return m
    for m in st.members:
        if m['kind'] == 'struct' and m['count'] == 1 and m['off'] <= off < m['off'] + m['size']:
            r = member_at(m['struct'], off - m['off'], size, count, kind, sub)
            if r:
                return dict(r, prefix=m['name'] + '.' + r.get('prefix', ''))
    return None


def map_chain(local, header, chain, problems):
    parts = re.findall(r'\.(\w+)|\[([^\]]*)\]', chain)
    out = ''
    lt, ht, base = local, header, 0
    i = 0
    while i < len(parts):
        name, idx = parts[i]
        if not name:
            problems.append('index without member in ' + chain)
            return None
        lm = [m for m in lt.members if m['name'] == name]
        if not lm:
            problems.append('no local member ' + name)
            return None
        lm = lm[0]
        hm = member_at(ht, lm['off'], lm['size'], lm['count'], lm['kind'], lm['struct'])
        if hm:
            out += '.' + hm.get('prefix', '') + hm['name']
            i += 1
            if i < len(parts) and parts[i][1] != '':
                out += '[' + parts[i][1] + ']'
                i += 1
            if lm['kind'] == 'struct':
                if lm['struct'] is hm['struct'] or lm['struct'].size == hm['struct'].size:
                    lt, ht = lm['struct'], hm['struct']
                    continue
            if i < len(parts):
                problems.append('cannot descend ' + chain)
                return None
            return out
        if lm['kind'] != 'struct' and lm['count'] == 1 and i == len(parts) - 1:
            p = scalar_path(ht, lm['off'], lm['size'], lm['kind'])
            if p:
                return out + p
        problems.append('no header field for %s at 0x%X (%s x%d)' % (name, lm['off'], lm['kind'], lm['count']))
        return None
    return out


def convert(path, var, header_file, header_type):
    src = open(path).read()
    m = re.search(r'^extern (?:"C" )?(?:struct )?(\w+) %s;\n' % var, src, re.M)
    if not m:
        return None, ['no extern for ' + var]
    ltype = m.group(1)
    env = cstruct.Env().parse(src)
    if ltype not in env.types:
        return None, ['cannot parse local type ' + ltype]
    local = env.types[ltype]
    henv = cstruct.Env().parse(open(os.path.join(ROOT, 'include', header_file)).read())
    header = henv.types[header_type]
    problems = []

    def sub(mm):
        r = map_chain(local, header, mm.group(1), problems)
        return var + (r if r is not None else mm.group(1))
    body = re.sub(r'\b%s((?:\.\w+|\[[^\]]*\])+)' % var, sub, src)
    if re.search(r'\b%s\b(?![.\[])' % var, body.replace(m.group(0), '')):
        rest = re.findall(r'.{0,20}\b%s\b(?![.\[]).{0,10}' % var, body.replace(m.group(0), ''))
        if any('&' + var not in r for r in rest):
            problems.append('bare use of ' + var)
    if problems:
        return None, problems
    body = body.replace(m.group(0), '')
    uses = len(re.findall(r'\b%s\b' % ltype, body))
    if uses:
        tdef = re.search(r'^typedef struct %s \{[^}]*\} %s;\n' % (ltype, ltype), body, re.M)
        if tdef and uses == 2 and ltype != header_type:
            body = body.replace(tdef.group(0), '')
        elif tdef and ltype == header_type and uses == 2:
            body = body.replace(tdef.group(0), '')
        else:
            return None, ['local type %s still used' % ltype]
    inc = '#include "%s"\n' % header_file
    if body.startswith('extern "C" {\n'):
        body = 'extern "C" {\n' + inc + body[len('extern "C" {\n'):]
    else:
        body = inc + body
    return body, []


if __name__ == '__main__':
    var, header_file, header_type = sys.argv[1:4]
    write = '-w' in sys.argv
    for p in [a for a in sys.argv[4:] if a != '-w']:
        out, probs = convert(p, var, header_file, header_type)
        if out is None:
            print('SKIP', p, '; '.join(probs)[:200])
        else:
            print('OK', p)
            if write:
                open(p, 'w').write(out)
