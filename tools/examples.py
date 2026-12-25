#!/usr/bin/env python3
"""Matched functions most like an unmatched one, as worked examples for drafting.

Scores every matched function against the target by instruction shape (similar.py:
shingle votes, then difflib over shapes) and by the named functions both call, and
writes one Markdown file per target: its assembly, asmfacts.py facts and the sources
of the best examples with their flags. Give the files to whoever drafts (Codex).

  python3 tools/examples.py NAME [NAME...] [-k 4] [--out DIR]
  python3 tools/examples.py --remaining --max-size 512 --out DIR
  python3 tools/examples.py --range 0x088C0000 0x08900000 --out DIR
Without --out, prints the examples found for each target.
"""
import argparse
import difflib
import os
import re
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import matches
import similar
from target import lines_of

CALL = re.compile(r'^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(?:jal|j)\s+(\w+)', re.M)


def callees():
    src = open(os.path.join(ROOT, 'asm', '0.s')).read()
    out = {}
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel', src, re.M | re.S):
        out[name] = {c for c in CALL.findall(body) if not c.startswith('.L')}
    return out


def generic(c):
    return re.fullmatch(r'func_[0-9A-F]{8}', c) is None


class Index:
    def __init__(self):
        self.fs = similar.functions()
        self.calls = callees()
        done = matches.addresses()
        info = matches.load()
        self.src = {x: (p, info[p]) for x, p in matches.by_address().items()}
        self.matched = {n: v for n, v in self.fs.items() if v[0] in done and len(v[1]) >= 4}
        self.todo = {n: v for n, v in self.fs.items() if v[0] not in done}
        self.shi = {}
        self.by_shingle = defaultdict(set)
        self.by_callee = defaultdict(set)
        for n, (_, t) in self.matched.items():
            self.shi[n] = similar.shingles(t)
            for s in self.shi[n]:
                self.by_shingle[s].add(n)
            for c in self.calls.get(n, ()):
                self.by_callee[c].add(n)

    def best(self, name, k):
        a, t = self.fs[name]
        mine = similar.shingles(t)
        votes = defaultdict(int)
        for s in mine:
            for m in self.by_shingle.get(s, ()):
                votes[m] += 1
        pool = {m for m, _ in sorted(votes.items(), key=lambda kv: -kv[1])[:40]}
        mycalls = {c for c in self.calls.get(name, ()) if generic(c)}
        cv = defaultdict(int)
        for c in mycalls:
            for m in self.by_callee.get(c, ()):
                cv[m] += 1
        pool |= {m for m, _ in sorted(cv.items(), key=lambda kv: -kv[1])[:40]}
        rows = []
        for m in pool:
            if m == name:
                continue
            mt = self.matched[m][1]
            shape = difflib.SequenceMatcher(None, t, mt, autojunk=False).ratio()
            theirs = {c for c in self.calls.get(m, ()) if generic(c)}
            union = mycalls | theirs
            shared = len(mycalls & theirs) / len(union) if union else 0.0
            score = 0.7 * shape + 0.3 * shared if mycalls else shape
            rows.append((score, shape, shared, m))
        rows.sort(reverse=True)
        out, seen = [], set()
        for r in rows:
            p = self.source_of(r[3])
            if p and p[0] not in seen:
                seen.add(p[0])
                out.append(r)
            if len(out) == k:
                break
        return out

    def source_of(self, name):
        hit = self.src.get(self.matched[name][0])
        if not hit:
            return None
        path, info = hit
        flags = info[-1] if isinstance(info, (list, tuple)) else ''
        return path, flags


def facts(name):
    try:
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'pipeline', 'asmfacts.py'), name],
                           capture_output=True, text=True, timeout=120, cwd=ROOT)
        return r.stdout.strip()
    except Exception as e:
        return 'asmfacts failed: %s' % e


def flags_of(path):
    for line in open(os.path.join(ROOT, 'symbols', 'matches.tsv')):
        f = line.rstrip('\n').split('\t')
        if f[0] == path:
            return f[3] if len(f) > 3 else ''
    return ''


def write_one(ix, name, rows, out, with_facts):
    a, t = ix.fs[name]
    lines = ['# %s (0x%08X, %d bytes)' % (name, a, len(t) * 4), '',
             'Write C/C++ that compiles to exactly this function with SNC (see AGENTS.md). The examples',
             'below are matched functions with the most similar code; their sources show the idioms and',
             'the flag set (-O2 = C, -O2 CPP = C++, -O2 -Xc=cp = old C++ dialect) that matched.', '',
             '## Target assembly', '', '```']
    lines += [l.split(' /*')[0].rstrip() for l in lines_of(name)]
    lines += ['```', '']
    if with_facts:
        lines += ['## asmfacts.py', '', '```', facts(name), '```', '']
    for score, shape, shared, m in rows:
        path, _ = ix.source_of(m)
        fl = flags_of(path)
        body = open(os.path.join(ROOT, path)).read()
        if len(body) > 12000:
            body = body[:12000] + '\n...'
        lines += ['## Example %s (score %.2f: shape %.2f, shared calls %.2f), %s, flags %s' % (
            m, score, shape, shared, path, fl), '', '```cpp', body.rstrip(), '```', '']
    with open(os.path.join(out, name + '.md'), 'w') as fh:
        fh.write('\n'.join(lines))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('-k', type=int, default=4)
    ap.add_argument('--remaining', action='store_true', help='every unmatched game function')
    ap.add_argument('--range', nargs=2, type=lambda x: int(x, 0))
    ap.add_argument('--max-size', type=int, default=1 << 30)
    ap.add_argument('--out')
    ap.add_argument('--no-facts', action='store_true')
    args = ap.parse_args()
    ix = Index()
    names = list(args.names)
    if args.remaining or args.range:
        lo, hi = args.range or (0, 0x0896E000)
        names += [n for n, (a, t) in sorted(ix.todo.items(), key=lambda kv: kv[1][0])
                  if lo <= a < hi and len(t) * 4 <= args.max_size]
    if args.out:
        os.makedirs(args.out, exist_ok=True)
    index = []
    for n in names:
        if n not in ix.fs:
            print('no function', n)
            continue
        rows = ix.best(n, args.k)
        if args.out:
            write_one(ix, n, rows, args.out, not args.no_facts)
            index.append('%s %s' % (n, ' '.join('%s:%.2f' % (m, s) for s, _, _, m in rows)))
        else:
            print(n)
            for s, sh, c, m in rows:
                print('  %.2f  shape %.2f  calls %.2f  %-28s %s' % (s, sh, c, m, ix.source_of(m)[0]))
    if args.out:
        with open(os.path.join(args.out, 'INDEX.txt'), 'w') as fh:
            fh.write('\n'.join(index) + '\n')
        print('%d files in %s' % (len(index), args.out))


if __name__ == '__main__':
    main()
