"""C++-aware mutation search over near-miss drafts, scored by the exact matcher (gccmatch).

usage: mutperm.py POOL.json STATE.json ROUNDS [K] [MAXFUNCS]
POOL maps func -> [score, source, flags]. STATE keeps the current best per function between runs.
Each round: for every function, K mutants of its best source (1-3 random mutations each) are
compiled in one gccmatch batch; an improvement replaces the best, a match is saved to src/.
"""
import json, os, random, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from m2cfix2 import fix_args, fix_steps, fix_addr, ptrfix, loopguard3

REPO = '/home/claude/ccc-decomp'
ID = r'[A-Za-z_][\w]*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\]\[]+\])*'

def body_span(s, fn):
    m = re.search(r'\b%s\s*\([^;{]*\)\s*\{' % fn, s)
    if not m: return None
    i = m.end(); depth = 1
    while i < len(s) and depth:
        depth += {'{': 1, '}': -1}.get(s[i], 0); i += 1
    return m.end(), i - 1

def m_swap_cmp(s, fn):
    ms = list(re.finditer(r'(%s) (==|!=) (%s)' % (ID, ID), s))
    if not ms: return s
    m = random.choice(ms)
    return s[:m.start()] + '%s %s %s' % (m.group(3), m.group(2), m.group(1)) + s[m.end():]

def m_swap_add(s, fn):
    ms = list(re.finditer(r'(?<![\w)\]])(%s) ([+|&^*]) (%s)(?![\w(\[])' % (ID, ID), s))
    if not ms: return s
    m = random.choice(ms)
    return s[:m.start()] + '%s %s %s' % (m.group(3), m.group(2), m.group(1)) + s[m.end():]

SIGN = [('s32', 'u32'), ('int', 'unsigned int'), ('s16', 'u16'), ('s8', 'u8'), ('short', 'unsigned short'), ('char', 'unsigned char')]
def m_sign(s, fn):
    sp = body_span(s, fn)
    if not sp: return s
    # declarations inside the function and its parameter list
    head = s.rfind('\n', 0, s.find(fn + '(', max(0, sp[0] - 400))) + 1
    region = s[head:sp[1]]
    cands = []
    for a, b in SIGN:
        for m in re.finditer(r'\b(%s|%s)\b(?=\s+\*?\s*\w+\s*[;,)=])' % (re.escape(a), re.escape(b)), region):
            cands.append((m, a, b))
    if not cands: return s
    m, a, b = random.choice(cands)
    new = b if m.group(1) == a else a
    region = region[:m.start()] + new + region[m.end():]
    return s[:head] + region + s[sp[1]:]

def m_swap_stmts(s, fn):
    sp = body_span(s, fn)
    if not sp: return s
    lines = s[sp[0]:sp[1]].split('\n')
    idx = [i for i in range(len(lines) - 1)
           if re.match(r'\s+[^{}]*;\s*$', lines[i]) and re.match(r'\s+[^{}]*;\s*$', lines[i + 1])
           and 'return' not in lines[i] + lines[i + 1] and lines[i].strip() and lines[i + 1].strip()]
    if not idx: return s
    i = random.choice(idx)
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    return s[:sp[0]] + '\n'.join(lines) + s[sp[1]:]

def m_ne0(s, fn):
    ms = list(re.finditer(r'if \((%s) != 0\)' % ID, s)) + list(re.finditer(r'if \((%s) == 0\)' % ID, s)) + list(re.finditer(r'if \(!(%s)\)' % ID, s)) + list(re.finditer(r'if \((%s)\)' % ID, s))
    if not ms: return s
    m = random.choice(ms); t = m.group(0); v = m.group(1)
    if '!= 0' in t: r = 'if (%s)' % v
    elif '== 0' in t: r = 'if (!%s)' % v
    elif t.startswith('if (!'): r = 'if (%s == 0)' % v
    else: r = 'if (%s != 0)' % v
    return s[:m.start()] + r + s[m.end():]

def m_temp_cond(s, fn):
    # hoist an if condition into a local
    sp = body_span(s, fn)
    if not sp: return s
    ms = [m for m in re.finditer(r'\n(\s+)if \(([^()]*(?:\([^()]*\)[^()]*)*)\) \{', s[sp[0]:sp[1]])]
    if not ms: return s
    m = random.choice(ms); ind, cond = m.group(1), m.group(2)
    rep = '\n%ss32 cond_t = %s;\n%sif (cond_t) {' % (ind, cond, ind)
    a = sp[0] + m.start(); b = sp[0] + m.end()
    return s[:a] + rep + s[b:]

def m_rule(s, fn):
    f = random.choice([lambda x: fix_args(x, fn), fix_steps, fix_addr, ptrfix, loopguard3, lambda x: re.sub(r'\bvoid \*', 's8 *', x)])
    return f(s)

def m_decl_order(s, fn):
    sp = body_span(s, fn)
    if not sp: return s
    b = s[sp[0]:sp[1]]
    m = re.match(r'(\s*\n)((?:\s+[\w ]+\**\s*\w+(?:\[\w+\])?;\n)+)', b)
    if not m: return s
    decls = m.group(2).rstrip('\n').split('\n')
    if len(decls) < 2: return s
    random.shuffle(decls)
    b = b[:m.start(2)] + '\n'.join(decls) + '\n' + b[m.end(2):]
    return s[:sp[0]] + b + s[sp[1]:]

FLP = {'char': 'byte', 'byte': 'char', 'short': 'ushort', 'ushort': 'short', 'int': 'uint', 'uint': 'int', 'undefined1': 'char', 'undefined2': 'short', 'undefined4': 'int'}
def m_castflip(s, fn):
    m0 = re.search(r'\b%s\s*\(' % fn, s); st = m0.start() if m0 else 0
    ms = [m for m in re.finditer(r'\((char|byte|short|ushort|int|uint|undefined1|undefined2|undefined4)( \*)?\)', s) if m.start() >= st]
    if not ms: return s
    m = random.choice(ms)
    return s[:m.start()] + '(%s%s)' % (FLP[m.group(1)], m.group(2) or '') + s[m.end():]

def m_ret0(s, fn):
    ms = list(re.finditer(r'return (-?\w+);', s))
    if not ms: return s
    m = random.choice(ms)
    if not re.match(r'-?(0x[0-9a-fA-F]+|\d+)$', m.group(1)): return s
    return s[:m.start()] + '{ int ret_v = %s; return ret_v; }' % m.group(1) + s[m.end():]

def m_zvar(s, fn):
    m0 = re.search(r'\b%s\s*\([^;{]*\)\s*\{' % fn, s)
    if not m0 or 'zv_' in s: return s
    b = m0.end()
    ms = [m for m in re.finditer(r'(?<=[(,])\s*(0|0x0)\s*(?=[,)])', s) if m.start() > b]
    if not ms: return s
    m = random.choice(ms)
    t = s[:m.start()] + 'zv_' + s[m.end():]
    return t[:b] + '\n  int zv_ = 0;' + t[b:]

def m_cmpzero(s, fn):
    pats = [(r'(%s) != 0\b' % ID, r'0 < \1'), (r'0 < (%s)' % ID, r'\1 != 0'), (r'(%s) == 0\b' % ID, r'\1 < 1'), (r'(%s) < 1\b' % ID, r'\1 == 0'),
            (r'(%s) > 0\b' % ID, r'\1 != 0')]
    a, b = random.choice(pats)
    ms = list(re.finditer(a, s))
    if not ms: return s
    m = random.choice(ms)
    return s[:m.start()] + re.sub(a, b, m.group(0)) + s[m.end():]

MUTS = [m_cmpzero, m_zvar, m_ret0, m_castflip, m_castflip, m_swap_cmp, m_swap_add, m_sign, m_sign, m_swap_stmts, m_ne0, m_temp_cond, m_rule, m_decl_order]

def mutate(s, fn):
    for _ in range(random.choice([1, 1, 2, 3])):
        s = random.choice(MUTS)(s, fn)
    return s

def evaluate(cands, flags, tag):
    path = '/opt/game/exp/mp_%s.py' % tag
    open(path, 'w').write('CANDS = %r\n' % cands)
    out = '/opt/game/mpout'
    env = dict(os.environ, GCC_WORK='/opt/sncw6', GCC_FLAGSETS=flags, WIBO='/opt/wibo', SNC_DIR='/opt/snc', TMPDIR='/opt/snct')
    subprocess.run(['python3', 'tools/gccmatch.py', out, path], cwd=REPO, env=env, capture_output=True, text=True)
    res = {}
    for l in open('/tmp/gccmiss.txt'):
        m = re.match(r'(func_\w+): v(\d+) (\d+):', l)
        if m: res[m.group(1)] = (int(m.group(3)), int(m.group(2)))
    for n in cands:
        if os.path.exists(os.path.join(out, n + '.cpp')) or os.path.exists(os.path.join(out, n + '.c')):
            res[n] = (0, None)
    return res

def main():
    pool = json.load(open(sys.argv[1]))
    stp = sys.argv[2]
    state = json.load(open(stp)) if os.path.exists(stp) else {}
    rounds = int(sys.argv[3]); K = int(sys.argv[4]) if len(sys.argv) > 4 else 20
    maxf = int(sys.argv[5]) if len(sys.argv) > 5 else 60
    for n, v in pool.items():
        if n not in state: state[n] = {'score': v[0], 'src': v[1], 'flags': v[2]}
    for r in range(rounds):
        os.system('find /opt/snct -mindepth 1 -mmin +1 -delete 2>/dev/null')
        live = [n for n in sorted(state, key=lambda k: state[k]['score'])
                if state[n]['score'] > 0 and not os.path.exists('%s/src/%s.cpp' % (REPO, n)) and not os.path.exists('%s/src/%s.c' % (REPO, n))][:maxf]
        groups = {}
        for n in live:
            fl = state[n]['flags']; fl = '-O2 CPP' if 'CPP' in fl else fl
            groups.setdefault(fl, []).append(n)
        improved = 0; matched = 0
        for fl, names in groups.items():
            cands = {}
            for n in names:
                base = state[n]['src']; seen = {base}
                vs = []
                for _ in range(K * 3):
                    m = mutate(base, n)
                    if m not in seen: seen.add(m); vs.append(m)
                    if len(vs) >= K: break
                if vs: cands[n] = vs
            res = evaluate(cands, fl, 'r')
            for n, (sc, vi) in res.items():
                if n not in cands: continue
                if sc == 0:
                    matched += 1; state[n]['score'] = 0
                    print('MATCH', n, flush=True)
                elif sc < state[n]['score'] and vi is not None and vi < len(cands[n]):
                    state[n]['score'] = sc; state[n]['src'] = cands[n][vi]; improved += 1
        json.dump(state, open(stp, 'w'))
        print('round', r, 'live', len(live), 'improved', improved, 'matched', matched, flush=True)

if __name__ == '__main__':
    main()
