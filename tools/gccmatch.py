#!/usr/bin/env python3
"""Match library functions built with Sony psp-gcc (CRI) in the workspace, no Windows tools needed.

usage: LM_REGION=cri gccmatch.py OUTDIR BATCH.py [BATCH.py ...]
Every candidate (C++ `extern "C"` drafts are turned into C) is compiled with each flag set in
FLAGSETS (tools/lmrun.py compile_gcc: cc1 + psp-as from GCC_DIR) and compared word for word.
The first exact match is written to OUTDIR/<func>.c with a header naming the compiler and flags.
"""
import base64
import json
import os
import re
import runpy
import subprocess
import sys
import zlib
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__))))
import lm  # noqa: E402

FLAGSETS = os.environ.get('GCC_FLAGSETS', 'gcc171 -O2 -G0|gcc131 -O2 -G0').split('|')
NAMES = {'gcc131': 'Sony psp-gcc 1.3.1 (GCC 3.3.3)', 'gcc171': 'Sony psp-gcc 1.7.1 (GCC 3.3.3)',
         'gcc33': 'GCC 3.3.3 PSP build (tools/gcc33)'}


def to_c(src):
    """Drafts are C++ (compiled with cc1plus, extern "C" keeps the names unmangled)."""
    src = re.sub(r'\b(D_[0-9A-F]{8})\[\]', r'\1[1]', src)  # C: no arithmetic on &incomplete[]
    return src


def void_callees(src):
    """GCC schedules differently around a call whose callee returns void (v0 is not set): declare
    every callee whose result is unused as void."""
    out = src
    for m in re.finditer(r'extern "C" (?:int|unsigned char|void\*|float) (func_[0-9A-F]{8}|\w+)\(([^)]*)\);', src):
        f = m.group(1)
        body = src[m.end():]
        if re.search(r'(=|return|\(|,)\s*%s\(' % re.escape(f), body):
            continue
        out = out.replace(m.group(0), 'extern "C" void %s(%s);' % (f, m.group(2)))
    return out


def sorted_stores(src):
    """GCC moves stores around; the source usually writes fields in declaration (offset) order.
    Sort each run of `x->fNN = ...;` statements on the same base by offset."""
    def fix(m):
        stmts = re.findall(r'\s*\w+->f([0-9A-F]+) = [^;{}]*;', m.group(0))
        parts = re.findall(r'\s*\w+->f[0-9A-F]+ = [^;{}]*;', m.group(0))
        if len(parts) < 2 or len({re.match(r'\s*(\w+)->', s).group(1) for s in parts}) != 1:
            return m.group(0)
        order = sorted(range(len(parts)), key=lambda i: int(stmts[i], 16))
        return ''.join(' ' + parts[i].strip() for i in order)
    return re.sub(r'(?:\s*\w+->f[0-9A-F]+ = [^;{}]*;){2,}', fix, src)


def run_chunk(jobs, k):
    job = base64.b64encode(zlib.compress(json.dumps({'flags': FLAGSETS[0], 'jobs': jobs}).encode())).decode()
    env = dict(os.environ, WORK=os.environ.get('GCC_WORK', '/tmp') + '/gccw%d' % k, GCC_DIR=os.environ.get('GCC_DIR', '/tmp/pspgcc'))
    r = subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), 'lmrun.py')],
                       input=job, capture_output=True, text=True, env=env)
    return r.stdout.splitlines()


def main():
    outdir = sys.argv[1]
    os.makedirs(outdir, exist_ok=True)
    cands = {}
    for b in sys.argv[2:]:
        for f, vs in runpy.run_path(b)['CANDS'].items():
            cands.setdefault(f, [])
            for v in vs:
                for w in (to_c(v), void_callees(to_c(v)), sorted_stores(to_c(v)), sorted_stores(void_callees(to_c(v)))):
                    if w not in cands[f]:
                        cands[f].append(w)
    done = {os.path.splitext(p)[0] for p in os.listdir(outdir)}
    addrs = lm.sym_addrs()
    jobs, labels = [], {}
    for f, vs in cands.items():
        if f in done:
            continue
        ws, vram, names = lm.func_words(f)
        srcs, lab = [], []
        for fl in FLAGSETS:
            for v in vs:
                srcs.append('//FLAGS:%s\n%s' % (fl, v))
                lab.append((fl, v))
        for s in srcs:
            names.update(re.findall(r'\b[A-Za-z_]\w*\b', s))
        labels[f] = lab
        jobs.append({'f': f, 'words': ws, 'vram': vram, 'srcs': srcs,
                     'addrs': {n: addrs.get(n, int(n[2:], 16) if re.match(r'D_[0-9A-F]{8}$', n) else None) for n in names if n in addrs or re.match(r'D_[0-9A-F]{8}$', n)}})
    n = max(1, os.cpu_count() or 1)
    chunks = [jobs[i::n] for i in range(n)]
    lines = []
    with ThreadPoolExecutor(n) as ex:
        for out in ex.map(run_chunk, chunks, range(n)):
            lines += out
    got = 0
    miss = []
    best = {}
    for line in lines:
        f, res = line.split(': ', 1)
        m = re.match(r'M(\d+)$', res)
        if not m:
            miss.append(line)
            mv = re.match(r'v(\d+) (\d+):', res)
            if mv:
                best[f] = (int(mv.group(2)), labels[f][int(mv.group(1))][1], labels[f][int(mv.group(1))][0])
            continue
        fl, src = labels[f][int(m.group(1))]
        a = lm.func_words(f)[1]
        if fl.split()[0] in NAMES:
            ver, opts = fl.split(None, 1)
            comp = NAMES[ver]
        else:
            comp, opts = 'SNC 1.2.7503.0', fl
        ext = '.cpp' if 'extern "C"' in src else '.c'
        open(os.path.join(outdir, f + ext), 'w').write(
            '/* 0x%08X — matches %s %s. */\n%s\n' % (a, comp, opts, src))
        got += 1
    json.dump(best, open(os.environ.get('GCC_BEST', '/tmp/gccbest.json'), 'w'))
    open(os.environ.get('GCC_MISS', '/tmp/gccmiss.txt'), 'w').write('\n'.join(sorted(miss)) + '\n')
    print('%d / %d matched' % (got, len(jobs)))


if __name__ == '__main__':
    main()
