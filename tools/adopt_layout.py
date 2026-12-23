#!/usr/bin/env python3
"""Give layouts their shared type in the sources that hold, pass or draw them.

A value is a layout when it is the first argument of a function of the 2D layout framework.
For each source, one step at a time, keeping a step only if the code still compiles to the original:
- private struct copies of a layout become Layout (game/layout.h);
- `char lay[0x60]` (or a longer array that starts with layouts) in a private screen struct becomes
  `Layout lay`, with what follows left in a char array;
- untyped layout pointers (members, parameters, locals) become Layout *;
- the first parameter of the private prototypes becomes Layout *.

  python3 tools/adopt_layout.py [--from 08804000] [--to 088BD700] [--dry] [files...]
"""
import argparse
import multiprocessing as mp
import os
import re
from concurrent.futures import ProcessPoolExecutor

import adopt_types
import adopt_vectors
import matches
from adopt_header import Layout as Calc

ROOT = matches.ROOT
SIZE = 0x60
NOT = {'Layout_FindPartPtr', 'Layout_DrawFrame', 'Layout_GetPartOffset', 'Layout_DrawPart', 'Layout_DrawPartA', 'Layout_DrawPartB'}
FN = r'\b(Layout_\w+|func_088B6(?:[A-F])\w\w|func_088B7\w{3}|func_088B8[0-9A-E]\w\w|func_088B9(?:A04|A70|AD8|B28|B60|BB0|C38|D74))\s*\('
SKIP_WORDS = {'return', 'else', 'do', 'case'}


def calls(text):
    """(is_prototype, name, start, end) of the first argument of every layout call or prototype."""
    for m in re.finditer(FN, text):
        if m.group(1) in NOT:
            continue
        i, depth = m.end(), 0
        while i < len(text) and (depth or text[i] not in ',)'):
            depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(text[i], 0)
            i += 1
        before = re.search(r'(\w+|\S)\s*$', text[:m.start()])
        w = before.group(1) if before else ';'
        proto = w == '*' or (re.match(r'\w', w) and w not in SKIP_WORDS)
        yield bool(proto), m.group(1), m.end(), i
    for v in VARS:
        for m in re.finditer(r'(?:\bLayout\s*\*\s*|(?<![\w.>*]))%s\s*=(?!=)\s*' % v, text):
            i, depth = m.end(), 0
            while i < len(text) and (depth or text[i] not in ',);'):
                depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(text[i], 0)
                i += 1
            yield False, '=', m.end(), i


VARS = []


def ctx():
    return adopt_types.header_ctx()


def add_include(text):
    if '"game/layout.h"' in text or '"game/layout_funcs.h"' in text:
        return text
    incs = list(re.finditer(r'^#include .*\n', text, re.M))
    top = [m for m in incs if '{' not in text[:m.start()]]
    if top:
        return text[:top[-1].end()] + '#include "game/layout.h"\n' + text[top[-1].end():]
    return '#include "game/layout.h"\n\n' + text


def protos(text, ty):
    """Rewrite the first parameter of the private prototypes to ty."""
    out, at = '', 0
    for p, name, a, b in calls(text):
        if not p:
            continue
        old = text[a:b]
        end = re.match(r'[^;{}]*', text[b:]).end() + b
        if text[end:end + 1] == '{' or not old.strip() or old.strip() == 'void' or '...' in old:
            continue
        nm = re.match(r'\s*(?:const\s+)?(?:struct\s+|unsigned\s+)?\w+[\s*&]*?\b(\w+)?\s*$', old)
        keep = ''
        k = re.match(r'\s*(?:const\s+)?(?:struct\s+|unsigned\s+)?(\w+)\s*([*&]*)\s*(\w+)?\s*$', old)
        if not k or k.group(2) not in ('*', ''):
            continue
        if k.group(3):
            keep = k.group(3)
        out += text[at:a] + ty + ' *' + keep
        at = b
    return out + text[at:]


def private(text):
    """Private structs that are layouts themselves."""
    bodies = Calc(text).bodies
    found = {}
    decl = {}
    for m in re.finditer(r'\b(?:struct\s+)?(\w+)\s*[*&]\s*(\w+)\s*[;,=)]', text):
        if m.group(1) in bodies:
            decl[m.group(2)] = m.group(1)
    for p, name, a, b in calls(text):
        arg = text[a:b].strip()
        m = re.match(r'(?:const\s+)?(?:struct\s+)?(\w+)\s*\*\s*\w*$', arg) if p else None
        t = m.group(1) if m else decl.get(arg)
        if t in bodies:
            found[t] = found.get(t, 0) + 1
    lay = Calc(ctx() + text)
    res = []
    for t in found:
        try:
            size = lay.layout(t)[1]
        except Exception:
            continue
        if size <= SIZE:
            res.append(t)
    if 'Layout' in bodies and 'Layout' not in res:
        res.append('Layout')
    return res


def members(text):
    """(struct, member) pairs that are passed as layouts."""
    lay = Calc(ctx() + text)
    own = Calc(text).bodies
    names = {}
    for s in own:
        try:
            for f in lay.layout(s)[0]:
                names.setdefault(f[0], []).append((s, f))
        except Exception:
            pass
    res = {}
    for p, name, a, b in calls(text):
        if p:
            continue
        arg = re.sub(r'^(?:\(\s*(?:void|int|char)\s*\*?\s*\)\s*)+', '', text[a:b].strip())
        arg = arg.strip('() ')
        m = re.match(r'&?\s*(?:\w+(?:\([^()]*\))?(?:\[[^\]]*\])?\s*(?:->|\.)\s*)+(\w+)', arg)
        nm = m.group(1) if m else (arg if re.match(r'\w+$', arg) else None)
        if nm in names and len({x[0] for x in names[nm]} - {x for x in ()}) == 1:
            s, f = names[nm][0]
            if m or re.search(r'\b%s\b' % nm, own[s][0]):
                res[(s, nm)] = f
    return res


def offsets(text, nm, unit, total):
    """Offsets of the layouts inside a char member, and whether it is indexed as an array."""
    offs, idx = set(), False
    for p, name, a, b in calls(text):
        if p:
            continue
        arg = text[a:b]
        m = re.search(r'\b%s\b\s*(?:\[([^\]]*)\]|\+\s*([^,()]+|\([^()]*\)))?' % nm, arg)
        if not m:
            continue
        k = m.group(1) or m.group(2)
        if k is None:
            offs.add(0)
            continue
        k = k.strip().strip('()')
        if re.match(r'(0x[0-9A-Fa-f]+|\d+)$', k):
            offs.add(int(k, 0) * unit)
        else:
            idx = True
    return offs, idx


def split_member(text, s, nm, f):
    """char nm[N] -> Layout members plus the bytes in between."""
    fname, off, size, kind, dims = f
    if kind[0] == 'struct' or not dims or len(dims) != 1 or size not in (1, 4):
        return None
    total = size * dims[0]
    offs, idx = offsets(text, nm, size, total)
    if idx:
        if total % SIZE:
            return None
        offs = set(range(0, total, SIZE))
    offs = sorted(o for o in offs if o + SIZE <= total)
    if not offs or any((off + o) % 16 for o in offs) or any(b - a < SIZE for a, b in zip(offs, offs[1:])):
        return None
    parts, at = [], 0
    whole = idx or (len(offs) > 1 and offs == list(range(0, total, SIZE)))
    if whole:
        parts = [(0, total, 'L')]
    else:
        for o in offs:
            if o > at:
                parts.append((at, o, 'c'))
            parts.append((o, o + SIZE, 'L'))
            at = o + SIZE
        if at < total:
            parts.append((at, total, 'c'))

    def pname(a, k):
        return nm if a == 0 else ('%s_%X' % (nm, a) if k == 'L' else 'pad%X' % (off + a))
    decl = ' '.join('Layout %s;' % nm + '' if whole and False else
                    ('Layout %s[%d];' % (nm, total // SIZE) if whole else 'Layout %s;' % pname(a, k)) if k == 'L'
                    else '%s %s[0x%X];' % (kind[1], pname(a, k), (b - a) // size) for a, b, k in parts)
    body, x, y = Calc(text).bodies[s]
    seg = text[x:y]
    new, n = re.subn(r'\b(?:unsigned\s+)?\w+\s+%s\s*\[[^\]]*\]\s*;' % nm, decl, seg, count=1)
    if not n:
        new, n = re.subn(r'\b((?:unsigned\s+)?\w+)\s+((?:\w+(?:\[[^\]]*\])?\s*,\s*)*)%s\s*\[[^\]]*\]\s*([,;])' % nm,
                         lambda m: (m.group(1) + ' ' + re.sub(r',\s*$', '; ', m.group(2)) if m.group(2) else '') + decl + (' ' + m.group(1) if m.group(3) == ',' else ''), seg, count=1)
        if not n:
            return None

    def use(m):
        base, k = m.group(2), m.group(3) or m.group(4)
        amp = m.group(1)
        if k is not None:
            k = k.strip().strip('()')
        if whole:
            if k is None:
                return '&%s%s[0]' % (base, nm) if False else base + nm
            if re.match(r'(0x[0-9A-Fa-f]+|\d+)$', k):
                o = int(k, 0) * size
                return m.group(0) if o % SIZE else '&%s%s[%d]' % (base, nm, o // SIZE)
            mm = re.match(r'(.*?)\s*\*\s*(0x60|96|0x18|24)$', k) or re.match(r'(0x60|96|0x18|24)\s*\*\s*(.*)$', k)
            if not mm:
                return m.group(0)
            e = mm.group(1) if not re.match(r'(0x60|96|0x18|24)$', mm.group(1)) else mm.group(2)
            return '&%s%s[%s]' % (base, nm, e)
        o = 0 if k is None else int(k, 0) * size if re.match(r'(0x[0-9A-Fa-f]+|\d+)$', k) else None
        if o is None:
            return m.group(0)
        for a, b, kd in parts:
            if a <= o < b:
                if kd == 'L':
                    if o == a:
                        return '&' + base + pname(a, kd)
                    return '(char *)&%s%s + 0x%X' % (base, pname(a, kd), o - a)
                d = (o - a) // size
                return base + pname(a, kd) + (' + 0x%X' % d if d else '')
        return m.group(0)
    rest = lambda t: re.sub(r'(&?)((?:\b\w+(?:\([^()]*\))?(?:\[[^\]]*\])?\s*(?:->|\.)\s*)+)%s\b(?:\s*\[([^\]]*)\]|\s*\+\s*(0x[0-9A-Fa-f]+|\w+\s*\*\s*\w+|\d+|\([^()]*\)))?' % nm, use, t)
    return rest(text[:x]) + new + rest(text[y:])


def pointer_member(text, s, nm, f):
    if f[4] or f[3][0] != 'p' and f[3] != ('prim', 'int'):
        return None
    body, x, y = Calc(text).bodies[s]
    seg, n = re.subn(r'\b(?:struct\s+)?(?:void|char|int|unsigned|\w+)\s*\*\s*%s\s*;' % nm, 'Layout *%s;' % nm, text[x:y], count=1)
    if not n:
        seg, n = re.subn(r'\bint\s+%s\s*;' % nm, 'Layout *%s;' % nm, text[x:y], count=1)
    return text[:x] + seg + text[y:] if n else None


def variables(text):
    names = []
    for p, name, a, b in calls(text):
        arg = text[a:b].strip()
        if not p and re.match(r'[A-Za-z_]\w*$', arg) and arg not in names:
            names.append(arg)
    return names


def cast(text, v):
    """Cast what is assigned to a layout pointer."""
    return re.sub(r'(\bLayout\s*\*\s*%s\s*=(?!=)\s*|(?<![\w.>*])%s\s*=(?!=)\s*)(?!\s*(?:\(Layout|0\s*[,;]))((?:[^,;()]|\([^()]*\))+)(?=[,;])' % (v, v),
                  lambda m: m.group(1) + '(Layout *)' + (m.group(2) if re.match(r'[\w.>\-]+$', m.group(2)) else '(' + m.group(2) + ')'), text)


def pad_stub(text, t):
    """Grow a private stub that only names the start of a layout, taking the bytes from the padding after each use."""
    size = Calc(ctx() + text).layout(t)[1]
    if size == SIZE:
        return text
    grow = SIZE - size
    body, a, b = Calc(text).bodies[t]
    rest = [text[:a], text[b:]]
    out = []
    for part in rest:
        def sub(m):
            n = eval(m.group(4), {}, {})
            k = len(re.findall(r'\[\s*(\w+)\s*\]', m.group(2) or ''))
            c = int(re.search(r'\[\s*(\w+)\s*\]', m.group(2)).group(1), 0) if k else 1
            left = n - grow * c
            if left < 0:
                raise KeyError('no room after %s' % m.group(1))
            return m.group(1) + (' char %s[0x%X];' % (m.group(3), left) if left else '')
        out.append(re.sub(r'(\b(?:struct\s+)?%s\s+\w+(\s*\[\s*\w+\s*\])?\s*;)\s*char\s+(\w+)\s*\[([^\]]+)\]\s*;' % t, sub, part))
    text = out[0] + text[a:b] + out[1]
    a = Calc(text).bodies[t][1]
    i = text.index('{', a) + 1
    j, depth = i, 1
    while depth:
        depth += {'{': 1, '}': -1}.get(text[j], 0)
        j += 1
    return text[:j - 1] + ' char pad%X[0x%X]; ' % (size, grow) + text[j - 1:]


def chains(text, t, ren):
    """s->lay.count, where lay is a member of private type t."""
    for nm in set(re.findall(r'\b%s\s+(\w+)\s*(?:\[[^\]]*\])?\s*;' % t, text)) - {None}:
        for k, v in ren.items():
            text = re.sub(r'((?:\.|->)%s(?:\[[^\]]*\])?\s*\.\s*)%s\b' % (nm, re.escape(k)), r'\g<1>' + v, text)
    return text


def retype_int(text, v):
    return re.sub(r'\b(?:int|s32|undefined4|unsigned int)\s*\**\s*%s\b(?=\s*[,)])' % v, 'Layout *' + v, text)


def retype(text, v):
    return re.sub(r'\b(?:const\s+)?(?:struct\s+)?(?:void|char|int|s32)\s*\*\s*%s\b(?=\s*[,)=;])' % v, 'Layout *' + v, text)


def step(name, flags, base, new, log, what):
    """Accept new (or a variant with other prototypes) if it still matches."""
    if new is None or new == base:
        return base
    why = ''
    for t in dict.fromkeys([new, protos(new, 'Layout'), protos(new, 'void')]):
        ok, why = adopt_types.compare(name, add_include(t), flags)
        if ok:
            log.append('+' + what)
            return add_include(t)
    log.append('-%s (%s)' % (what, why))
    return base


def convert(job):
    path, flags = job
    text = old = open(os.path.join(ROOT, path)).read()
    name = os.path.splitext(os.path.basename(path))[0]
    log = []
    try:
        for t in private(text):
            try:
                base = add_include(text) if 'Layout' != t else text
                new, ren, add = adopt_types.rewrite(pad_stub(base, t), t, 'Layout', 'game/layout.h', ctx())
                if add:
                    log.append('-%s (new fields %s)' % (t, sorted(add)))
                    continue
                text = step(name, flags, text, chains(new, 'Layout', ren), log, 'type ' + t)
            except (KeyError, SyntaxError, NameError, ZeroDivisionError, ValueError) as e:
                log.append('-type %s (%s)' % (t, e))
        for v in variables(text):
            VARS[:] = []
            new = retype(text, v)
            if new != text:
                VARS[:] = [v]
                whole = new
                for (s, nm), f in sorted(members(new).items()):
                    cur = members(whole).get((s, nm))
                    if cur:
                        whole = split_member(whole, s, nm, cur) or whole
                VARS[:] = []
                for cand in dict.fromkeys([new, whole, cast(new, v), cast(whole, v)]):
                    got = step(name, flags, text, cand, [], '')
                    if got != text:
                        text = got
                        log.append('+var ' + v)
                        break
                else:
                    step(name, flags, text, whole, log, 'var ' + v)
            elif retype_int(text, v) != text:
                text = step(name, flags, text, retype_int(text, v), log, 'param ' + v)
        for (s, nm), f in sorted(members(text).items()):
            cur = members(text).get((s, nm))
            if not cur:
                continue
            text = step(name, flags, text, split_member(text, s, nm, cur) or pointer_member(text, s, nm, cur), log, '%s.%s' % (s, nm))
        if text != old:
            new = protos(text, 'Layout')
            if new != text:
                ok, why = adopt_types.compare(name, new, flags)
                text = new if ok else text
        elif re.search(r'\bLayout_|func_088B[678]', text):
            text = step(name, flags, text, protos(text, 'Layout'), log, 'prototypes')
    except Exception as e:
        log.append('! %s: %s' % (type(e).__name__, e))
    return path, text if text != old else None, log


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='*')
    ap.add_argument('--from', dest='lo', default='08804000')
    ap.add_argument('--to', dest='hi', default='088BD700')
    ap.add_argument('--dry', action='store_true')
    args = ap.parse_args()
    rows = matches.load()
    jobs = []
    for p, r in rows.items():
        if p.count('/') != 1 or not int(args.lo, 16) <= int(str(r[0]), 16 if isinstance(r[0], str) else 10) < int(args.hi, 16) or (args.files and p not in args.files):
            continue
        if next(calls(open(os.path.join(ROOT, p)).read()), None):
            jobs.append((p, matches.flagset(*r[1:])))
    ctx()
    adopt_vectors.start()
    n = 0
    with ProcessPoolExecutor(8, mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for path, new, log in ex.map(convert, jobs, chunksize=2):
            if new:
                n += 1
                if not args.dry:
                    open(os.path.join(ROOT, path), 'w').write(new)
            print(path, '; '.join(log), flush=True)
    print('%d of %d sources changed' % (n, len(jobs)))


if __name__ == '__main__':
    main()
