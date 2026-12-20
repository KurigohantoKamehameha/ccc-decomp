#!/usr/bin/env python3
"""Evidence for naming matched functions still called func_XXXXXXXX.

For every such function: its module (symbols/modules.tsv), the strings it references,
its named callers and callees, the named globals it touches, the nearest named
functions before and after it, and its source. One Markdown file per module, plus
TODO.txt (module, count). Names go back as `ADDRESS NAME` lines for tools/rename.py.

  python3 tools/name_evidence.py --out DIR [--module ui/poem] [--all]
Without --all, only matched functions are listed.
"""
import argparse
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import matches

BASE = 0x08804000
UNNAMED = re.compile(r'^func_[0-9A-F]{8}$')


def load_image():
    return open(os.path.join(ROOT, 'bin', 'jp_image.bin'), 'rb').read()


def cstr(img, a):
    o = a - BASE
    if not 0x1A36A0 <= o < len(img):
        return None
    e = img.find(b'\0', o, o + 256)
    if e <= o:
        return None
    try:
        s = img[o:e].decode('shift_jis')
    except UnicodeDecodeError:
        return None
    return s if len(s) >= 2 and all(c.isprintable() for c in s) else None


def functions():
    src = open(os.path.join(ROOT, 'asm', '0.s')).read()
    out = []
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel', src, re.M | re.S):
        a = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8})', body)
        if a:
            out.append((int(a.group(1), 16), name, body))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True)
    ap.add_argument('--module')
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()
    img = load_image()
    fs = functions()
    done = matches.addresses()
    src_of = {v[0]: p for p, v in matches.load().items()}
    module = {}
    for line in open(os.path.join(ROOT, 'symbols', 'modules.tsv')):
        p = line.rstrip('\n').split('\t')
        if len(p) >= 3:
            module[int(p[0], 16)] = p[2]
    calls, strings, globs = {}, {}, {}
    callers = collections.defaultdict(set)
    for a, n, body in fs:
        cs = set(re.findall(r'\bjal\s+(\w+)', body))
        calls[n] = cs
        for c in cs:
            callers[c].add(n)
        ss = []
        for m in re.finditer(r'%lo\(D_([0-9A-F]{8})(?:\+0x([0-9A-F]+))?\)', body):
            s = cstr(img, int(m.group(1), 16) + int(m.group(2) or '0', 16))
            if s and s not in ss:
                ss.append(s)
        strings[n] = ss
        globs[n] = sorted({g for g in re.findall(r'%(?:lo|hi)\((\w+)', body) if not g.startswith('D_')})
    named = [(a, n) for a, n, _ in fs if not UNNAMED.match(n)]
    pos = {a: i for i, (a, _) in enumerate(named)}
    import bisect
    keys = [a for a, _ in named]
    groups = collections.defaultdict(list)
    for a, n, body in fs:
        if not UNNAMED.match(n) or (not args.all and a not in done):
            continue
        mod = module.get(a, '?')
        if args.module and mod != args.module:
            continue
        groups[mod].append((a, n))
    os.makedirs(args.out, exist_ok=True)
    todo = []
    for mod, items in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        lines = ['# Module %s: %d unnamed functions' % (mod, len(items)), '']
        for a, n in items:
            i = bisect.bisect_left(keys, a)
            before = named[i - 1][1] if i > 0 else '-'
            after = named[i][1] if i < len(named) else '-'
            nc = sorted(c for c in calls[n] if not UNNAMED.match(c))
            ncr = sorted(c for c in callers.get(n, ()) if not UNNAMED.match(c))
            ucr = len(callers.get(n, ())) - len(ncr)
            lines += ['## %s (0x%08X)' % (n, a), '',
                      '- neighbours: %s ... %s' % (before, after),
                      '- calls: %s' % (', '.join(nc) or '-') + (' (+%d unnamed)' % (len(calls[n]) - len(nc)) if len(calls[n]) > len(nc) else ''),
                      '- called by: %s' % (', '.join(ncr) or '-') + (' (+%d unnamed)' % ucr if ucr else ''),
                      '- globals: %s' % (', '.join(globs[n]) or '-'),
                      '- strings: %s' % (' | '.join(strings[n][:8]) or '-'), '']
            p = src_of.get(a)
            if p:
                body = open(os.path.join(ROOT, p)).read()
                if len(body) > 4000:
                    body = body[:4000] + '\n...'
                lines += ['```cpp', body.rstrip(), '```', '']
        fn = re.sub(r'[^\w]+', '_', mod) + '.md'
        open(os.path.join(args.out, fn), 'w').write('\n'.join(lines))
        todo.append('%-24s %5d  %s' % (mod, len(items), fn))
    open(os.path.join(args.out, 'TODO.txt'), 'w').write('\n'.join(todo) + '\n')
    print('%d modules, %d functions -> %s' % (len(todo), sum(len(v) for v in groups.values()), args.out))


if __name__ == '__main__':
    main()
