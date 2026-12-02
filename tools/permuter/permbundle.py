#!/usr/bin/env python3
"""Build a folder of decomp-permuter jobs from saved near-miss drafts (SNC functions only).

usage: permbundle.py OUTDIR MAXSCORE best1.json [best2.json ...]

linux/compile.sh builds each job in its draft's own mode (flags.txt: CPP = .cpp full C++,
-Xc=cp = older C++ dialect on a .c file, else C). Drafts using C++ features are skipped.
Each best*.json maps FUNC -> [score, source, flags] (written by tools/gccmatch.py).
For every function that is still unmatched (no src file) the lowest-score SNC draft is kept.
OUTDIR/FUNC/ gets base.c, target.s, settings.toml and flags.txt; OUTDIR/index.txt lists the
jobs from the smallest score up (score = differing instructions, function size in words).
"""
import glob
import json
import os
import re
import sys

out, maxscore = sys.argv[1], int(sys.argv[2])
best = {}
for f in sys.argv[3:]:
    try:
        d = json.load(open(f))
    except (OSError, ValueError):
        continue
    for fn, v in d.items():
        if not isinstance(v, list) or len(v) < 3 or not isinstance(v[0], int):
            continue
        sc, src, fl = v[0], v[1], v[2]
        if 'gcc' in fl or sc <= 0:
            continue
        if fn not in best or sc < best[fn][0]:
            best[fn] = (sc, src, fl)
have = set(os.path.basename(p).rsplit('.', 1)[0] for p in glob.glob('src/**/*.c*', recursive=True))
asm = open('asm/0.s').read()
rows = []
for fn, (sc, src, fl) in best.items():
    if fn in have or sc > maxscore:
        continue
    m = re.search(r'^glabel %s\n(.*?)^endlabel %s' % (re.escape(fn), re.escape(fn)), asm, re.M | re.S)
    if not m:
        continue
    body = []
    for l in m.group(1).split('\n'):
        l = re.sub(r'/\*.*?\*/', '', l).rstrip()
        if not l.strip():
            continue
        l = re.sub(r'\s*(jlabel|alabel)\s+(\S+)', r'\2:', l)
        body.append(l)
    words = sum(1 for l in body if not l.endswith(':') and not l.strip().startswith('.'))
    d = os.path.join(out, fn)
    s = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    while 'extern "C" {' in s:  # drop a wrapping block; compile.sh adds one back
        i = s.index('extern "C" {'); s = s[:i] + s[i + len('extern "C" {'):]
        j = s.rstrip().rfind('}'); s = s[:j] + s[j + 1:]
    s = s.replace('extern "C" ', 'extern ')
    if re.search(r'\b(template|class|operator|virtual|new|delete|this)\b|::', s):
        continue  # C++-only draft: the permuter parses plain C
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, 'target.s'), 'w').write(
        '.set noreorder\n.set noat\n.text\n.globl %s\n.type %s, @function\n%s:\n%s\n.size %s, . - %s\n'
        % (fn, fn, fn, '\n'.join(body), fn, fn))
    names = [n for n in re.findall(r'\bstruct (\w+) \{', s) if not re.search(r'typedef struct %s \{' % n, s)]
    s = ''.join('typedef struct %s %s;\n' % (n, n) for n in dict.fromkeys(names)) + s
    if 'typedef unsigned char bool;' not in s:
        s = s.replace('bool ', 'int ').replace('true', '1').replace('false', '0')
    open(os.path.join(d, 'base.c'), 'w').write(s)
    flags = fl.strip()
    open(os.path.join(d, 'flags.txt'), 'w').write(flags + '\n')
    open(os.path.join(d, 'settings.toml'), 'w').write(
        'func_name = "%s"\ncompiler_type = "base"\nobjdump_command = "mips-linux-gnu-objdump -drz -m mips:4000"\n' % fn)
    rows.append((sc, words, fn, flags))
rows.sort()
with open(os.path.join(out, 'index.txt'), 'w') as fh:
    for sc, w, fn, fl in rows:
        fh.write('%s %d %d %s\n' % (fn, sc, w, fl))
print(len(rows), 'jobs in', out)
