import argparse
import multiprocessing
import os
import random
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)

import rabbitizer
import lm

REG_FIELDS = 0x03FFF800
I_REG_FIELDS = 0x03FF0000
FPU_OPS = {0x11, 0x31, 0x39, 0x35, 0x3D}


def key(w, m):
    i = rabbitizer.Instruction(w)
    op = w >> 26
    if i.isBranch():
        m &= 0xFFFF0000
    if op not in FPU_OPS:
        m &= ~(REG_FIELDS if op == 0 else I_REG_FIELDS)
    return (w & m, i.getOpcodeName())


def score(want, got, masks):
    raw = abs(len(want) - len(got))
    for i in range(min(len(want), len(got))):
        if (want[i] & masks[i]) != (got[i] & masks[i]):
            raw += 1
    if raw == 0:
        return 0, 0
    full = [0xFFFFFFFF] * len(want)
    ka = [key(w, m) for w, m in zip(want, full)]
    kb = [key(w, m) for w, m in zip(got, masks)]
    n, k = len(ka), len(kb)
    dp = [[0] * (k + 1) for _ in range(n + 1)]
    for i in range(n - 1, -1, -1):
        for j in range(k - 1, -1, -1):
            dp[i][j] = dp[i + 1][j + 1] + 1 if ka[i] == kb[j] else max(dp[i + 1][j], dp[i][j + 1])
    i = j = regs = moved = 0
    while i < n and j < k:
        if ka[i] == kb[j]:
            m = masks[j]
            if (want[i] & m) != (got[j] & m) and not rabbitizer.Instruction(want[i]).isBranch():
                regs += 1
            if i != j:
                moved += 1
            i += 1
            j += 1
        elif dp[i + 1][j] >= dp[i][j + 1]:
            i += 1
        else:
            j += 1
    structural = max(n, k) - dp[0][0]
    return 10000 * abs(n - k) + 1000 * structural + 10 * min(moved, 50) + regs, raw


def body_span(s, fn):
    m = re.search(r'\b%s\s*\([^;{]*\)\s*\{' % re.escape(fn), s)
    if not m:
        return None
    i, depth = m.end(), 1
    while i < len(s) and depth:
        depth += {'{': 1, '}': -1}.get(s[i], 0)
        i += 1
    return m.end(), i - 1


ID = r'[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\]\[]+\])*'


def in_body(fn):
    def deco(f):
        def g(s):
            sp = body_span(s, fn)
            if not sp:
                return s
            b = f(s[sp[0]:sp[1]])
            return s if b is None else s[:sp[0]] + b + s[sp[1]:]
        return g
    return deco


def mutations(fn):
    @in_body(fn)
    def swap_operands(b):
        ms = list(re.finditer(r'(?<![\w)\].>])(%s) (==|!=|\+|\*|&|\||\^) (%s)(?![\w(\[])' % (ID, ID), b))
        if not ms:
            return None
        m = random.choice(ms)
        return b[:m.start()] + '%s %s %s' % (m.group(3), m.group(2), m.group(1)) + b[m.end():]

    @in_body(fn)
    def swap_statements(b):
        lines = b.split('\n')
        simple = lambda l: re.match(r'\s+[^{}]*;\s*$', l) and 'return' not in l and 'break' not in l
        idx = [i for i in range(len(lines) - 1) if simple(lines[i]) and simple(lines[i + 1])]
        if not idx:
            return None
        i = random.choice(idx)
        lines[i], lines[i + 1] = lines[i + 1], lines[i]
        return '\n'.join(lines)

    @in_body(fn)
    def toggle_sign(b):
        pairs = [('int ', 'unsigned int '), ('short ', 'unsigned short '), ('char ', 'unsigned char ')]
        ms = []
        for a, c in pairs:
            ms += [(m, a, c) for m in re.finditer(r'(?<!unsigned )\b%s(?=\**\s*\w+\s*[;=,])' % a.strip(), b)]
            ms += [(m, c, a) for m in re.finditer(r'\b%s(?=\**\s*\w+\s*[;=,])' % c.strip(), b)]
        if not ms:
            return None
        m, a, c = random.choice(ms)
        return b[:m.start()] + c.strip() + b[m.end():]

    @in_body(fn)
    def flag_local(b):
        ms = list(re.finditer(r'(\w+\([^()]*?, )(\d+|0x[0-9A-Fa-f]+)(?=[,)])', b))
        if not ms:
            return None
        m = random.choice(ms)
        name = 'k%d' % random.randint(0, 999)
        line_start = b.rfind('\n', 0, m.start()) + 1
        indent = re.match(r'\s*', b[line_start:]).group(0)
        nb = b[:m.start()] + m.group(1) + name + b[m.end():]
        return nb[:line_start] + '%s{\n%sint %s = %s;\n' % (indent, indent, name, m.group(2)) + nb[line_start:nb.find('\n', m.start()) + 1] + indent + '}\n' + nb[nb.find('\n', m.start()) + 1:]

    @in_body(fn)
    def invert_if(b):
        ms = list(re.finditer(r'if \(([^()]*(?:\([^()]*\))?[^()]*)\) (\{[^{}]*\}|[^;{}]*;)\s*else (\{[^{}]*\}|[^;{}]*;)', b))
        if not ms:
            return None
        m = random.choice(ms)
        return b[:m.start()] + 'if (!(%s)) %s else %s' % (m.group(1), m.group(3), m.group(2)) + b[m.end():]

    @in_body(fn)
    def ne_zero(b):
        ms = list(re.finditer(r'if \((%s)\)' % ID, b)) + list(re.finditer(r'if \((%s) != 0\)' % ID, b))
        if not ms:
            return None
        m = random.choice(ms)
        v = m.group(1)
        new = 'if (%s)' % v if m.group(0).endswith('!= 0)') else 'if (%s != 0)' % v
        return b[:m.start()] + new + b[m.end():]

    @in_body(fn)
    def swap_decls(b):
        lines = b.split('\n')
        decl = lambda l: re.match(r'\s+(?:unsigned |signed |const )*\w+\s*\**\s*\w+(\s*=[^;]*)?;\s*$', l) and not re.match(r'\s+return\b', l)
        idx = [i for i in range(len(lines) - 1) if decl(lines[i]) and decl(lines[i + 1])]
        if not idx:
            return None
        i = random.choice(idx)
        lines[i], lines[i + 1] = lines[i + 1], lines[i]
        return '\n'.join(lines)

    return [swap_operands, swap_statements, toggle_sign, flag_local, invert_if, ne_zero, swap_decls]


def compile_score(src, fn, flags, want, addrs, vram, tag):
    import lmrun
    import subprocess
    try:
        obj, log = lmrun.compile_src(lm.expand(src), flags, tag)
    except subprocess.TimeoutExpired:
        return None
    if not obj:
        return None
    got, err = lmrun.words_of(obj, fn, addrs, vram)
    if err:
        return None
    ws, ms = got
    return score(want, ws, ms + [0xFFFFFFFF] * (len(ws) - len(ms)))


def worker(args):
    wid, src, fn, flags, seconds, seed, out = args
    os.environ['WORK'] = '/tmp/snperm/%d_w%d' % (os.getppid(), wid)
    os.makedirs(os.environ['WORK'], exist_ok=True)
    import importlib
    import lmrun
    importlib.reload(lmrun)
    random.seed(seed)
    want, vram, names = lm.func_words(fn)
    allnames = set(re.findall(r'\b[A-Za-z_]\w*\b', lm.expand(src)))
    addrs = {n: a for n, a in lm.sym_addrs().items() if n in allnames}
    best = compile_score(src, fn, flags, want, addrs, vram, 'b')
    if best is None:
        return None, src
    cur, cur_s = src, best
    best_src = src
    muts = mutations(fn)
    end = time.time() + seconds
    while time.time() < end:
        cand = cur
        for _ in range(random.choice([1, 1, 1, 2, 3])):
            cand = random.choice(muts)(cand)
        if cand == cur:
            continue
        s = compile_score(cand, fn, flags, want, addrs, vram, 'c')
        if s is None:
            continue
        if s[1] == 0:
            open(out, 'w').write(cand)
            return s, cand
        if s <= cur_s or random.random() < 0.02:
            cur, cur_s = cand, s
            if s < best:
                best, best_src = s, cand
                open(out + '.w%d' % wid, 'w').write(cand)
    return best, best_src


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src')
    ap.add_argument('func')
    ap.add_argument('--flags', default='-O2 CPP')
    ap.add_argument('--seconds', type=int, default=600)
    ap.add_argument('--workers', type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument('--out', default=None)
    a = ap.parse_args()
    src = open(a.src).read()
    out = a.out or '/tmp/snperm/%s.c' % a.func
    os.makedirs('/tmp/snperm', exist_ok=True)
    jobs = [(i, src, a.func, a.flags, a.seconds, random.randrange(1 << 30), out) for i in range(a.workers)]
    with multiprocessing.Pool(a.workers) as p:
        res = [r for r in p.map(worker, jobs) if r[0] is not None]
    if not res:
        print('%s: does not compile' % a.func)
        return
    best = min(res, key=lambda r: r[0])
    print('%s: guide %d raw %d%s' % (a.func, best[0][0], best[0][1], ' MATCH ' + out if best[0][1] == 0 else ''))


if __name__ == '__main__':
    main()
