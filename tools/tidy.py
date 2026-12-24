#!/usr/bin/env python3
"""Make generated one-line functions readable without changing their code.

Parameters called p0, p1, ... get a name from the evidence: the struct type they point to, the field they are stored
in, or the name the called function gives that argument. Byte offsets into a known struct become fields, and the body
is laid out over several lines. The most readable version that still compiles to the original code is kept.

  python3 tools/tidy.py files...
"""
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import adopt_types
import adopt_vectors
import matches
from adopt_header import Layout

GENERIC = re.compile(r'(?:p|a|r|v|arg|param|field|f|temp|var)_?\w?[0-9A-F]*$|\w$|\w\d$|pad\w*$|out$')
KEYWORDS = set('int char float short long double void unsigned signed const struct union enum if else for while do switch case default break continue return goto sizeof static extern inline volatile register auto typedef class new delete this public private protected template operator virtual bool true false friend try catch throw namespace using near far'.split())
PLACE = re.compile(r'(?:p\d|x\d|param_?\d+|arg\d|[a-z])$')
PARAMS = {}
CTX = {}


def split_args(s):
    out, depth, cur = [], 0, ''
    for c in s:
        if c == ',' and not depth:
            out.append(cur)
            cur = ''
            continue
        depth += (c in '([{') - (c in ')]}')
        cur += c
    return [x.strip() for x in out + [cur]] if s.strip() else []


def close(text, i):
    depth = 0
    while i < len(text):
        depth += {'(': 1, '{': 1, ')': -1, '}': -1}.get(text[i], 0)
        i += 1
        if not depth:
            return i
    raise ValueError('unbalanced')


def definition(text, name):
    """(start, open paren, open brace, end) of the definition of name."""
    for m in re.finditer(r'^[^\n;#]*\b%s\s*(\()' % re.escape(name), text, re.M):
        p = close(text, m.start(1))
        b = re.match(r'\s*\{', text[p:])
        if b:
            o = p + b.end() - 1
            return m.start(), m.start(1), o, close(text, o)
    return None


def collect():
    for p in matches.load():
        if not p.startswith('src/'):
            continue
        name = os.path.splitext(os.path.basename(p))[0]
        text = open(os.path.join(ROOT, p)).read()
        d = definition(text, name)
        if d:
            PARAMS[name] = [(re.findall(r'\w+', a) or [''])[-1] for a in split_args(text[d[1] + 1:close(text, d[1]) - 1])]


def offsets(body, params, lay):
    def sub(m):
        v, off = m.group(1), int(m.group(2), 0)
        t = params.get(v)
        if not t or t not in lay.bodies:
            return m.group(0)
        try:
            path, base, size = '', off, None
            while True:
                for f, o, s, kind, dims in lay.layout(t)[0]:
                    n = 1
                    for d in dims:
                        n *= d
                    if o <= base < o + s * n and not f.startswith('pad'):
                        path += ('.' if path else '') + f
                        base -= o
                        if dims:
                            if base % s:
                                return m.group(0)
                            if base:
                                path += '[%d]' % (base // s)
                                base = 0
                        break
                else:
                    return m.group(0)
                if not base:
                    return '((char *)&%s->%s)' % (v, path)
                if kind[0] != 'struct':
                    return m.group(0)
                t = kind[1]
        except (KeyError, AttributeError):
            return m.group(0)
    return re.sub(r'\(\(char\s*\*\)\s*(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\)', sub, body)


def pretty(body):
    """Lay out the text between the braces of a function."""
    out, depth, par, cur, i = [], 1, 0, '', 0
    quote = ''

    def flush():
        nonlocal cur
        s = re.sub(r'\s+', ' ', cur).strip()
        cur = ''
        if s:
            out.append('    ' * depth + s)
    while i < len(body):
        c = body[i]
        if quote:
            cur += c
            if c == '\\':
                i += 1
                cur += body[i]
            elif c == quote:
                quote = ''
        elif c in '"\'':
            quote = c
            cur += c
        elif c == '{' and not par and not re.search(r'=\s*$', cur):
            cur += '{'
            flush()
            depth += 1
        elif c == '}' and not par:
            if '{' in cur and cur.count('{') > cur.count('}'):
                cur += c
            else:
                flush()
                depth -= 1
                cur = '}'
                if not re.match(r'\s*(else|while|;)', body[i + 1:]):
                    flush()
                else:
                    cur += ' '
        elif c == ';' and not par:
            cur += c
            if cur.count('{') <= cur.count('}') or cur.strip().startswith('}'):
                flush()
        else:
            par += (c in '([') - (c in ')]')
            cur += c
            if c == ':' and not par and re.match(r'\s*(case\b[^:]*|default\s*):$', cur):
                depth -= 1
                flush()
                depth += 1
        i += 1
    flush()
    return '\n'.join(out)


def names(body, params, types):
    ren, taken = {}, set(re.findall(r'(?<!->)(?<!\.)\b[A-Za-z_]\w*', body)) | KEYWORDS

    def give(v, n):
        n = n[:1].lower() + n[1:]
        if n and not GENERIC.match(n) and n not in taken and v not in ren:
            ren[v] = n
            taken.add(n)
    for v in params:
        t = types.get(v)
        if t and PLACE.match(v) and re.match(r'[A-Z][A-Za-z]+$', t) and not re.match(r'(?:Local|Vec|Mat|State$|Obj$|Entry$|Sub$|Node$)', t):
            words = re.findall(r'[A-Z][a-z]*', t)
            give(v, words[-1])
            give(v, words[0])
    for v in params:
        if v in types or not PLACE.match(v):
            continue
        m = re.search(r'(?:->|\.)(\w+)(?:\[\w+\])?\s*=\s*\(?\s*%s\b(?!\s*(?:->|\[|[*/+\-&|<>?]))' % v, body)
        if m:
            give(v, m.group(1))
    for m in re.finditer(r'\b([A-Z]\w+)\s*\(', body):
        got = PARAMS.get(m.group(1))
        if not got:
            continue
        for a, n in zip(split_args(body[m.end():close(body, m.end() - 1) - 1]), got):
            a = re.sub(r'^\((?:int|void \*|char \*|unsigned int|unsigned char)\)', '', a).strip('() ')
            if a in params and PLACE.match(a):
                give(a, n)
    rs = sorted(set(re.findall(r'\b(r\d|ret)\b', body)))
    if len(rs) == 1 and rs[0] != 'ret':
        give(rs[0], 'result')
    return ren


def versions(text, name):
    d = definition(text, name)
    if not d:
        return
    head, sig = text[d[0]:d[1] + 1], text[d[1] + 1:close(text, d[1]) - 1]
    body, tail = text[d[2] + 1:d[3] - 1], text[d[3]:]
    params, types = [], {}
    for a in split_args(sig):
        w = re.findall(r'\w+', a)
        if w and w != ['void']:
            params.append(w[-1])
            m = re.match(r'(?:const\s+)?(?:struct\s+)?(\w+)\s*\*\s*\w+$', a)
            if m and m.group(1) not in ('void', 'char', 'int', 'short', 'float'):
                types[w[-1]] = m.group(1)
    before = text[:d[0]]
    lay = Layout(CTX['h'] + '\n' + before)
    soft = re.sub(r'\b0x([0-9])\b', r'\1', body)
    soft = re.sub(r'\breturn;\s*$', '', soft.strip()) if re.search(r'\bvoid\s+%s' % name, head) else soft
    plain = re.sub(r'!\(([^()=!<>&|]+) == ([^()=!<>&|]+)\)', r'\1 != \2', soft)
    short = body.count('\n') < 3
    if not short:
        soft = plain = body
    seen = set()
    for b in (plain, soft, body):
        for off in (True, False):
            c = offsets(b, types, lay) if off else b
            for named in (names(c, params, types), {v: n for v, n in names(c, params, types).items() if v in types}, {}):
                def ren(s):
                    return re.sub(r'(?<!->)(?<!\.)\b(%s)\b' % '|'.join(named), lambda m: named[m.group(1)], s) if named else s
                g = re.sub(r'(\w)\s*\*\s*(?=\w)', r'\1 *', ren(sig))
                v = before + re.sub(r'(\w)\* (?=\w)', r'\1 *', head) + g + ')\n{' + ('\n' + pretty(ren(c)) + '\n' if short else ren(c)) + '}' + ('\n' if not tail.strip() else tail)
                v = re.sub(r'^struct S\d;\n', '', v, flags=re.M)
                if v not in seen:
                    seen.add(v)
                    yield v, len(named)


def work(job):
    path, flags = job
    name = os.path.splitext(os.path.basename(path))[0]
    old = open(os.path.join(ROOT, path)).read()
    try:
        for v, n in versions(old, name):
            if v == old:
                return path, None
            if adopt_types.compare(name, v, flags)[0]:
                return path, v
    except (ValueError, IndexError, KeyError) as e:
        print(path, type(e).__name__, e)
    return path, None


def main():
    rows = matches.load()
    CTX['h'] = adopt_types.read_headers()
    collect()
    adopt_vectors.start()
    jobs = [(f, matches.flagset(*rows[f][1:])) for f in sys.argv[1:]]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, v in ex.map(work, jobs, chunksize=4):
            if v:
                n += 1
                open(os.path.join(ROOT, p), 'w').write(v)
            else:
                print('kept', p)
    print('%d of %d rewritten' % (n, len(jobs)))


if __name__ == '__main__':
    main()
