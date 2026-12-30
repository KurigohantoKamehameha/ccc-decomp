#!/usr/bin/env python3
"""Move blocks of a long function into inline helpers, wherever the function still matches afterwards.

A block is a run of whole statements. The locals it reads become parameters, those it changes become references, and a
`break` that would leave the block becomes `return`. The helpers get names like Shop_DrawPart1; `--save DIR` writes
the new source there and a list DIR/names.txt, whose second column takes the real names for `--apply DIR`.

  python3 tools/split_long.py --save DIR [--max 100] Function ...
  python3 tools/split_long.py --apply DIR
"""
import itertools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_vectors
import matches
import tweak

# A helper longer than this is as hard to read as what it came from.
HELPER = 70
NOT_TYPE = {'return', 'else', 'case', 'goto', 'delete', 'new', 'if', 'while', 'for', 'switch', 'do', 'break', 'continue', 'default', 'using'}
DECL = re.compile(r'^\s*(?:for \()?((?:static )?(?:const )?(?:volatile )?(?:unsigned |signed |struct |union )*\w+(?:<[^<>;=()]*>)?)( [*&]*\s*|\s+)(?=[A-Za-z_])(.*)$')


def indent(line):
    return len(line) - len(line.lstrip(' '))


def depth_split(s):
    out, d, cur = [], 0, ''
    for c in s:
        if c in '([{':
            d += 1
        elif c in ')]}':
            d -= 1
        if c == ',' and d == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return out + [cur]


def declared(line):
    """[(name, type, stars, array)] of a declaration line."""
    m = DECL.match(line)
    if not m or m.group(1).split()[-1] in NOT_TYPE or m.group(1).split()[0] in NOT_TYPE or m.group(1).startswith('static'):
        return []
    typ, stars, rest = m.group(1).strip(), m.group(2).strip(), m.group(3)
    if '(' in rest.split('=')[0].split(',')[0] and not re.match(r'\w+\([^;]*\);$', rest):
        return []
    rest = rest.split(';')[0]
    out = []
    for i, part in enumerate(depth_split(rest)):
        part = part.strip()
        k = re.match(r'([*&]*)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*(=|\(|\{|:|$)', part)
        if not k:
            continue
        out.append((k.group(2), typ, stars if i == 0 else k.group(1), k.group(3)))
    return out


class Func:
    def __init__(self, text, name):
        m = re.search(r'^(?=\w)(?!return)[^\n;=#]*?\b%s\(([^;{]*?)\)(?: const)?\n\{\n' % re.escape(name), text, re.M | re.S)
        self.ok = bool(m)
        if not m:
            return
        self.start, self.body = m.start(), m.end()
        self.end = text.index('\n}\n', m.end() - 1) + 1
        self.kind = re.sub(r'^(static |inline |extern |"C" )+', '', m.group(0)[:m.group(0).index(name)]).strip()
        self.lines = text[self.body:self.end].split('\n')[:-1]
        self.scope = []
        for p in depth_split(m.group(1).replace('\n', ' ')):
            k = re.match(r'\s*(.*?)([*&]*)\s*(\w+)((?:\[[^\]]*\])*)\s*$', p)
            if k and k.group(1).strip():
                self.scope.append((-1, 0, k.group(3), k.group(1).strip(), k.group(2) + ('*' if k.group(4) else ''), ''))
        for i, l in enumerate(self.lines):
            for d in declared(l):
                self.scope.append((i, indent(l) + (4 if l.strip().startswith('for (') else 0)) + d)

    def size(self):
        return len(self.lines)

    def visible(self, at):
        """Names that can be seen in front of line `at`."""
        out = {}
        for i, ind, n, t, s, a in self.scope:
            if i >= at:
                break
            if i >= 0 and any(indent(l) < ind and l.strip() for l in self.lines[i + 1:at + 1]):
                continue
            out[n] = (t, s, a)
        return out


def statements(lines, lo, hi, ind):
    """Start lines of the statements with this indent in [lo, hi)."""
    out = []
    for i in range(lo, hi):
        l = lines[i]
        if l.strip() and indent(l) == ind and not re.match(r'\s*(\}|else\b|case\b|default:|\{|\w+:$)', l):
            out.append(i)
    return out


def blocks(f, least, most):
    """All runs of statements, as (first, last + 1)."""
    seen = set()
    L = f.lines
    inds = sorted({indent(l) for l in L if l.strip()})
    for ind in inds:
        i = 0
        while i < len(L):
            if not L[i].strip() or indent(L[i]) < ind:
                i += 1
                continue
            j = i
            while j < len(L) and (not L[j].strip() or indent(L[j]) >= ind):
                if j > i and re.match(r' {%d}(case\b|default:)' % ind, L[j]):
                    break
                j += 1
            s = statements(L, i, j, ind)
            if s and s[0] == i + (1 if re.match(r'\s*(case|default)', L[i]) else 0) or s:
                e = s + [j]
                n = len(s)
                for a in range(n):
                    for b in range(a + 1, n + 1):
                        size = e[b] - e[a]
                        if size > most:
                            break
                        if size < least:
                            continue
                        x = (e[a], e[b])
                        if x not in seen:
                            seen.add(x)
                            whole = a == 0 and b == n or b == a + 1
                            yield x + (0 if whole else 1,)
            i = max(j, i + 1)


def outside(L, lo, hi, returns=False):
    """Lines in the block whose break or continue leaves it; None if a return or goto is there."""
    out, stack = [], []
    for i in range(lo, hi):
        t = L[i].strip()
        d = indent(L[i])
        while stack and t and d <= stack[-1] and not (d == stack[-1] and re.match(r'\}|\{|case|default|while', t)):
            stack.pop()
        if re.match(r'(for|while|switch) \(|do \{', t):
            stack.append(d)
        if re.search((r'' if returns else r'\breturn\b|') + r'\bgoto\b|^\w+:$', t) and not t.startswith('default'):
            return None
        if re.search(r'\b(break|continue);', t) and not stack:
            out.append(i)
    return out


def make(f, lo, hi, name, mode, force):
    L = f.lines
    seg = L[lo:hi]
    while seg and not seg[-1].strip():
        seg = seg[:-1]
    ends = seg[-1].strip().startswith('return') and indent(seg[-1]) == indent(seg[0]) and len(seg) > 1 and not re.match(r'\s*(if|for|while|else)\b', seg[-2])
    leave = outside(L, lo, lo + len(seg), ends)
    if ends and leave:
        return None
    if leave is None:
        return None
    tail_break = False
    if seg[-1].strip() == 'break;' and indent(seg[-1]) == indent(seg[0]):
        tail_break = True
        leave = [x for x in leave if x != lo + len(seg) - 1]
        seg = seg[:-1]
    if leave and (not tail_break or any('continue' in L[x] for x in leave)):
        return None
    body = [l.replace('break;', 'return;') if lo + i in leave else l for i, l in enumerate(seg)]
    code = '\n'.join(body)
    vis = f.visible(lo)
    inner = set()
    for i, ind, n, t, s, a in f.scope:
        if lo <= i < hi:
            if ind == indent(seg[0]):
                if any(re.search(r'(?<![.>\w])%s\b' % n, l) for l in L[hi:]) and not any(x[2] == n and x[0] >= hi for x in f.scope):
                    return None
                inner.add(n)
    pars, args = [], []
    for n, (t, s, a) in vis.items():
        uses = [m.start() for m in re.finditer(r'(?<![.\w"])(?<!->)%s\b' % n, code)]
        if not uses or n in inner:
            continue
        changed = re.search(r'(?<![.\w])(?<!->)%s(?:\.\w+|\[[^\]]*\])*\s*(?:[-+*/|&^%%]|<<|>>)?=(?!=)|(?:\+\+|--)%s\b(?!->)|\b%s(?:\+\+|--)|&%s\b(?!->)' % (n, n, n, n), code)
        if a:
            pars.append('%s %s(&%s)%s' % (t, s, n, a))
        elif '&' in s:
            pars.append('%s %s%s' % (t, s, n))
        elif changed or mode == 'ref':
            pars.append('%s %s&%s' % (t, s, n))
        elif mode == 'cref' and not s:
            pars.append('%s&%s' % (t + ' ' if t.startswith('const') else 'const ' + t + ' ', n))
        else:
            pars.append('%s %s%s' % (t, s, n))
        args.append(n)
    pars = [re.sub(r'([*&]) ', r'\1', p) for p in pars]
    cut = indent(seg[0]) - 4
    body = [l[cut:] if len(l) > cut else l for l in body]
    kind = f.kind if ends else 'void'
    helper = '%s %s%s(%s)\n{\n%s\n}\n' % ('FORCE_INLINE' if force else 'static inline', kind + ('' if kind.endswith('*') else ' '), name, ', '.join(pars), '\n'.join(body))
    call = ' ' * indent(seg[0]) + ('return ' if kind != 'void' else '') + '%s(%s);' % (name, ', '.join(args))
    if ends and kind == 'void':
        call += '\n' + ' ' * indent(seg[0]) + 'return;'
    new = L[:lo] + [call] + ([' ' * indent(seg[0]) + 'break;'] if tail_break else []) + L[hi:]
    return helper, new


def spot(text, f):
    """Where a helper for f goes: in front of f, and of its extern "C" when that opens right there."""
    m = re.search(r'extern "C" \{\n\n?$', text[:f.start])
    return m.start() if m else f.start


def apply(text, f, made):
    helper, new = made
    at = spot(text, f)
    t = text[:at] + helper + '\n' + text[at:f.body] + '\n'.join(new) + '\n' + text[f.end:]
    if 'FORCE_INLINE' in helper and 'game/force_inline.h' not in t:
        t = t.replace('#include "game/', '#include "game/force_inline.h"\n#include "game/', 1)
    return t


def fits(text, flags, name):
    obj, _ = tweak.compile_text(text, flags)
    return bool(obj) and adopt_vectors.same(obj, name, text, True)


def lean(text, flags, name):
    """The source up to the function, as far as that still compiles to the original."""
    f = Func(text, name)
    head = text[:f.start]
    tail = '\n}\n' if head.count('extern "C" {\n') > len(re.findall(r'^\}\n(?=\n|$)', head, re.M)) else ''
    for t in (text[:f.end + 2], text[:f.end + 2] + '}\n'):
        if fits(t, flags, name):
            return t
    return text


CTX = {}


def trial(job):
    text, flags, name, lo, hi, hname = job
    f = Func(text, name)
    done = set()
    for force, mode in itertools.product((False, True), ('val', 'ref', 'cref')):
        made = make(f, lo, hi, hname, mode, force)
        if not made:
            return None
        if made[0] in done:
            continue
        done.add(made[0])
        if fits(apply(text, f, made), flags, name):
            return lo, hi, mode, force
    return None


def main():
    args = sys.argv[1:]
    if args[0] == '--apply':
        return put(args[1])
    out, most = args[1], 100
    args = args[2:]
    if args[0] == '--max':
        most = int(args[1])
        args = args[2:]
    os.makedirs(out, exist_ok=True)
    import multiprocessing as mp
    from concurrent.futures import ProcessPoolExecutor
    where = {}
    for p, r in matches.load().items():
        for n in matches.members(os.path.splitext(os.path.basename(p))[0]):
            where[n] = p, matches.flagset(*r[1:])
    tweak.start()
    with ProcessPoolExecutor(int(os.environ.get('JOBS', 12)), mp_context=mp.get_context('fork'), initializer=tweak.start) as ex:
        for name in args:
            path, flags = where[name]
            saved = os.path.join(out, os.path.basename(path))
            text = open(saved if os.path.exists(saved) else path).read()
            f = Func(text, name)
            if not f.ok or path.endswith('.c'):
                print(name, 'not found' if not f.ok else 'is C')
                continue
            first, parts, dead = f.size(), 0, set()
            short = lean(text, flags, name)
            while f.size() >= most and parts < 9:
                hname = '%s_Part%d' % (name, parts + 1)
                cap = min(HELPER, f.size() * 6 // 10)
                cand = sorted(blocks(f, 9, cap), key=lambda b: (b[2], b[0] - b[1]))
                cand = [c[:2] for c in cand if '\n'.join(f.lines[c[0]:c[1]]) not in dead and make(f, c[0], c[1], hname, 'val', False)]
                hit, g = None, Func(short, name)
                for k in range(0, min(len(cand), 480), 48):
                    group = cand[k:k + 48]
                    for c, r in zip(group, ex.map(trial, [(short, flags, name, a, b, hname) for a, b in group])):
                        if r and not hit:
                            hit = r
                        elif not r:
                            dead.add('\n'.join(f.lines[c[0]:c[1]]))
                    if hit:
                        break
                if not hit:
                    break
                lo, hi, mode, force = hit
                new = apply(text, f, make(f, lo, hi, hname, mode, force))
                if not tweak.good(path, new, flags):
                    dead.add('\n'.join(f.lines[lo:hi]))
                    continue
                short = apply(short, g, make(g, lo, hi, hname, mode, force))
                text = new
                f = Func(text, name)
                parts += 1
            if parts:
                open(saved, 'w').write(text)
                with open(os.path.join(out, 'names.txt'), 'a') as h:
                    for i in range(parts):
                        h.write('%s %s_Part%d ?\n' % (path, name, i + 1))
            print('%s: %d -> %d lines, %d helpers' % (name, first, f.size(), parts), flush=True)


def put(out):
    by = {}
    for l in open(os.path.join(out, 'names.txt')):
        p, a, b = l.split()
        by.setdefault(p, []).append((a, b))
    rows = matches.load()
    tweak.start()
    for p, names in by.items():
        t = open(os.path.join(out, os.path.basename(p))).read()
        for a, b in names:
            if b == '?':
                print('no name for', a)
            else:
                t = re.sub(r'\b%s\b' % a, b, t)
        for b in {b for _, b in names if b != '?'}:
            same = [m for m in re.finditer(r'^(?:FORCE_INLINE|static inline) [^\n]*?%s\(.*?^\}\n\n' % b, t, re.M | re.S)]
            for m in reversed(same[1:]):
                if m.group(0) == same[0].group(0):
                    t = t[:m.start()] + t[m.end():]
        if tweak.good(p, t, matches.flagset(*rows[p][1:])):
            open(p, 'w').write(t)
            print('ok', p)
        else:
            print('MISS', p)


if __name__ == '__main__':
    main()
