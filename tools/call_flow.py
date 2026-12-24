#!/usr/bin/env python3
"""Which results and arguments of the game's functions are really used, followed through functions that only pass them on.

A wrapper `int f(void) { return g(); }` says nothing about g: f's result counts only when somebody uses it. The same holds for
arguments: a parameter that is only handed to a function that ignores it is not needed.

  python3 tools/call_flow.py            list functions whose declared result or parameter count disagrees with the calls
"""
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import module_headers as mh

CAST = r'(?:\((?:const |unsigned |struct )*\w+ ?\**\)\s*)*\(*'


def calls(body, names):
    """(name, args, kind) for each call in a body; kind is use, drop or pass (only returned)."""
    for m in re.finditer(r'\b([A-Za-z_]\w*)\(', body):
        if m[1] not in names:
            continue
        end, depth = m.end(), 1
        while depth and end < len(body):
            depth += (body[end] == '(') - (body[end] == ')')
            end += 1
        args = mh.split(body[m.end():end - 1])
        args = [a.strip() for a in args if a.strip()]
        before, after = body[max(0, m.start() - 160):m.start()], body[end:end + 40]
        kind = 'use'
        closed = re.match(r'\)*\s*;', after)
        if re.search(r'(?:^|[;{}]|\)|\belse|:)\s*(?:\(void\)\s*)?$', before) and closed and not re.search(r'(?<!if )(?<!while )(?<!for )\((?:const |unsigned |struct )*\w+ ?\**\)\s*$', before):
            kind = 'drop'
        elif re.search(r'\breturn\s+%s$' % CAST, before) and closed:
            kind = 'pass'
        else:
            v = re.search(r'\b(\w+)\s*=\s*%s$' % CAST, before)
            if v and closed:
                rest = [x for x in re.finditer(r'\b%s\b' % v[1], body) if x.start() != max(0, m.start() - 160) + v.start(1)]
                rest = [x for x in rest if not re.search(r'(?:\bint|\*|\w)\s+\**$', body[max(0, x.start() - 120):x.start()]) or re.search(r'\breturn\s+$', body[max(0, x.start() - 120):x.start()])]
                if all(re.search(r'\breturn\s+%s$' % CAST, body[max(0, x.start() - 120):x.start()]) and re.match(r'\)*\s*;', body[x.end():x.end() + 20]) for x in rest):
                    kind = 'pass' if rest else 'drop'
        yield m[1], args, kind


def gather(sc):
    names = set(sc.names)
    ret, par, sites, needs = {}, {}, collections.defaultdict(list), {}
    for n, p in sc.names.items():
        text = open(os.path.join(ROOT, p)).read()
        m = re.search(mh.HEAD % re.escape(n) + r'(?=\{)', text)
        if not m:
            continue
        a, b = mh.body_of(text, m.start())
        ret[n], par[n] = mh.squash(m[2]), mh.params(m[4]) or []
        rest = text[:m.start()] + ' ' + text[b:]
        body = text[a:b]
        for g, args, kind in calls(body, names):
            sites[g].append((n, args, kind))
        for g, args, kind in calls(re.sub(mh.HEAD % r'\w+' + ';', '', rest), names):
            sites[g].append((n, args, 'use' if kind != 'drop' else kind))
        for g in set(re.findall(r'\b[A-Za-z_]\w*\b(?!\s*\()', body + rest)) & names:
            sites[g].append((n, None, 'address'))
        needs[n] = body
    return ret, par, sites, needs


def used_results(ret, sites):
    """Functions whose result somebody really uses, directly or through functions that return it."""
    real = {g for g, s in sites.items() if any(k == 'use' or k == 'address' and ret.get(g) != 'void' for _, _, k in s)}
    while True:
        more = {g for g, s in sites.items() if g not in real and any(k == 'pass' and f in real for f, _, k in s)}
        if not more:
            return real
        real |= more


def needed_params(par, sites, bodies):
    """(function, index) of parameters that are used other than by handing them to a function that ignores them."""
    names = set(par)
    weak, need = collections.defaultdict(list), set()
    for n, ps in par.items():
        body = bodies[n]
        handed = collections.Counter()
        for g, args, _ in calls(body, names):
            for j, x in enumerate(args):
                x = re.sub(r'^(?:\([\w \*]+\)\s*)+', '', x)
                if re.fullmatch(r'\w+', x):
                    handed[x] += 1
                    weak[(g, j)].append((n, x))
        for i, (_, p) in enumerate(ps):
            if p and len(re.findall(r'\b%s\b' % p, body)) > handed[p]:
                need.add((n, i))
    index = {(n, p): i for n, ps in par.items() for i, (_, p) in enumerate(ps) if p}
    todo = list(need)
    while todo:
        for f, x in weak[todo.pop()]:
            k = (f, index.get((f, x), -1))
            if k[1] >= 0 and k not in need:
                need.add(k)
                todo.append(k)
    return need


def report():
    sc = mh.Scan()
    ret, par, sites, bodies = gather(sc)
    real = used_results(ret, sites)
    need = needed_params(par, sites, bodies)
    out = {'result': [], 'noresult': [], 'fewer': []}
    for n in sorted(ret):
        if n in real and ret[n] == 'void':
            out['result'].append(n)
        if n not in real and ret[n] != 'void':
            out['noresult'].append(n)
        k = len(par[n])
        while k and (n, k - 1) not in need:
            k -= 1
        own = {f: {x for _, x in par.get(f, [])} for f, _, _ in sites[n]}
        given = max([i + 1 for f, a, _ in sites[n] for i, x in enumerate(a or []) if x not in own[f]], default=0)
        least = [len(a) for _, a, _ in sites[n] if a is not None]
        if k < len(par[n]) and least and max(k, given, min(least)) < len(par[n]):
            out['fewer'].append((n, len(par[n]), max(k, given, min(least))))
    return out, ret, par, sites, need


if __name__ == '__main__':
    out, ret, par, sites, need = report()
    for k, v in out.items():
        print(k, len(v), v[:60])
