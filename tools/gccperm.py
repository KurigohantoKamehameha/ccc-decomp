#!/usr/bin/env python3
"""Second pass for near misses: statement-order permutations and type tweaks of the best draft.

usage: gccperm.py BEST.json OUT_BATCH.py [MAXDIFF]
BEST.json comes from gccmatch.py (/tmp/gccbest.json: func -> [diffs, best source]). For every
function within MAXDIFF instructions: all orders of the body's top-level statements (bodies up
to 6 statements), int fields as signed/unsigned char/short, and a 64-bit return.
"""
import itertools
import json
import re
import sys


def split_body(src):
    i = src.rfind('{', 0, src.find('){') + 2) if '){' in src else -1
    j = src.rfind('}')
    if i < 0 or j < 0:
        return None
    body = src[i + 1:j]
    parts, depth, cur = [], 0, ''
    for ch in body:
        cur += ch
        if ch in '({':
            depth += 1
        elif ch in ')}':
            depth -= 1
            if ch == '}' and depth == 0:
                parts.append(cur.strip())
                cur = ''
        elif ch == ';' and depth == 0:
            parts.append(cur.strip())
            cur = ''
    if cur.strip():
        parts.append(cur.strip())
    return src[:i + 1], parts, src[j:]


def variants(src):
    out = []
    sp = split_body(src)
    if sp:
        head, parts, tail = sp
        ret = [p for p in parts if p.startswith('return')]
        rest = [p for p in parts if not p.startswith('return')]
        if 1 < len(rest) <= 6 and all('{' not in p for p in rest):
            for perm in itertools.permutations(rest):
                out.append(head + ' ' + ' '.join(perm + tuple(ret)) + ' ' + tail)
    for a, b in (('int', 'signed char'), ('int', 'unsigned char'), ('int', 'short'), ('int', 'unsigned short'),
                 ('signed char', 'unsigned char'), ('unsigned char', 'signed char'), ('int', 'unsigned int')):
        for m in re.finditer(r'\b%s (f[0-9A-F]+);' % re.escape(a), src):
            out.append(src[:m.start()] + b + ' ' + m.group(1) + ';' + src[m.end():])
    m = re.search(r'(\w[\w ]*?) (func_[0-9A-F]{8})\(', src)
    if m and 'return' in src:
        out.append(src.replace(m.group(0), 'long long %s(' % m.group(2), 1))
    seen, res = set(), []
    for v in out:
        if v != src and v not in seen:
            seen.add(v)
            res.append(v)
    return res[:800]


best = json.load(open(sys.argv[1]))
maxd = int(sys.argv[3]) if len(sys.argv) > 3 else 8
cands = {f: variants(s) for f, (d, s) in best.items() if d <= maxd}
cands = {f: v for f, v in cands.items() if v}
open(sys.argv[2], 'w').write('CANDS = %r\n' % cands)
print(len(cands), 'functions,', sum(len(v) for v in cands.values()), 'variants')
