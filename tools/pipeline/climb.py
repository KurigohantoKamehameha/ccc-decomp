import os, re, sys, random, difflib, time, json, argparse, multiprocessing as mp

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)

JT_RE = re.compile(r'\. \+ 4 \+ \(-?0x[0-9A-F]+ << 2\)')


def norm(lmrun, w, pc):
    return JT_RE.sub('L', lmrun.dis(w, pc))


class Target:
    def __init__(self, name):
        import lm, lmrun
        self.name = name
        self.want, self.vram, _ = lm.func_words(name)
        self.A = [norm(lmrun, w, self.vram + 4 * i) for i, w in enumerate(self.want)]
        self.case_of = self.map_cases()

    def map_cases(self):
        asm = open(os.path.join(ROOT, 'asm/0.s')).read()
        i = asm.index('glabel %s\n' % self.name)
        body = asm[i:i + 4000]
        jm = re.search(r'%hi\((jtbl_[0-9A-F]+)\)', body)
        if not jm:
            return {}
        head = body[:jm.start()]
        base = 0
        bm = re.findall(r'addiu\s+\$?\w+, \$?\w+, -0x([0-9A-F]+)\n[^\n]*sltiu', head)
        if bm:
            base = int(bm[-1], 16)
        data = ''
        for fn in os.listdir(os.path.join(ROOT, 'asm/data')):
            t = open(os.path.join(ROOT, 'asm/data', fn)).read()
            k = t.find('dlabel %s\n' % jm.group(1))
            if k >= 0:
                data = t[k:k + 40000]
                break
        entries = []
        for line in data.split('\n')[1:]:
            m = re.search(r'\.word \.L([0-9A-F]{8})', line)
            if not m:
                break
            entries.append(int(m.group(1), 16))
        starts = {}
        for idx, addr in enumerate(entries):
            starts.setdefault(addr, []).append(idx + base)
        order = sorted(starts)
        case_of = {}
        for n in range(len(self.A)):
            a = self.vram + 4 * n
            cur = None
            for s in order:
                if s <= a:
                    cur = s
                else:
                    break
            case_of[n] = starts[cur] if cur is not None else []
        return case_of


def compile_score(tgt, src, flags, tag):
    import bt, lm, lmrun
    s = bt.wrap(src) if flags != 'C' else re.sub(r'\b(D_[0-9A-F]{8})\[\]', r'\1[1]', src)
    opts = {'C': '-O2', 'CPP': '-O2 CPP', 'XC': '-O2 -Xc=cp'}[flags]
    try:
        obj, log = lmrun.compile_src(lm.expand(s), opts, tag)
    except Exception:
        return None
    if not obj:
        return None
    addrs = lm.sym_addrs()
    for n in set(re.findall(r'\b(?:D|func)_[0-9A-F]{8}\b', s)):
        addrs.setdefault(n, int(n[-8:], 16))
    got, err = lmrun.words_of(obj, tgt.name, addrs, tgt.vram)
    if err:
        return None
    B = [norm(lmrun, w, tgt.vram + 4 * i) for i, w in enumerate(got[0])]
    sm = difflib.SequenceMatcher(None, tgt.A, B, autojunk=False)
    ok = sum(b.size for b in sm.get_matching_blocks())
    bad = set()
    for t, i1, i2, j1, j2 in sm.get_opcodes():
        if t != 'equal':
            for k in range(max(i1, 0), max(i2, i1 + 1)):
                if k < len(tgt.A) and not re.match(r'(lui|lw)\s+\$at', tgt.A[k]):
                    for c in tgt.case_of.get(k, []):
                        bad.add(c)
    jt = sum(1 for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal' and all(re.match(r'(lui|lw)\s+\$at', x) for x in tgt.A[i1:i2]) and i2 > i1)
    perfect = len(B) == len(tgt.A) and all(t == 'equal' or all(re.match(r'(lui|lw)\s+\$at', x) for x in tgt.A[i1:i2]) for t, i1, i2, j1, j2 in sm.get_opcodes())
    return ok, sorted(bad), perfect


def find_func(src, name):
    m = re.search(r'\b%s\s*\([^)]*\)\s*\{' % re.escape(name), src)
    return m.end() - 1


def match_brace(src, i):
    d = 0
    k = i
    while k < len(src):
        c = src[k]
        if c == '{':
            d += 1
        elif c == '}':
            d -= 1
            if d == 0:
                return k
        k += 1
    return -1


def case_blocks(src, name):
    f = find_func(src, name)
    end = match_brace(src, f)
    body = src[f:end]
    sw = re.search(r'\n    switch \(', body)
    if not sw:
        return {}
    labs = []
    for m in re.finditer(r'\n    (?:case (\d+)|default):', body[sw.start():]):
        labs.append((sw.start() + m.start() + f, int(m.group(1)) if m.group(1) else -1))
    groups = []
    for p, c in labs:
        if groups and src[groups[-1][1]:p].strip() in ('', '{'):
            groups[-1][2].append(c)
            groups[-1][1] = p + len(src[p:].split('\n', 2)[1]) + 1
        else:
            groups.append([p, p + len(src[p:].split('\n', 2)[1]) + 1, [c]])
    blocks = {}
    for i, (p, e, cs) in enumerate(groups):
        q = groups[i + 1][0] if i + 1 < len(groups) else end
        for c in cs:
            blocks[c] = (p, q)
    return blocks


NEG = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def negate(cond):
    c = cond.strip()
    if '&&' in c or '||' in c or '?' in c:
        return '!(' + c + ')'
    if c.startswith('!') and not c.startswith('!='):
        inner = c[1:].strip()
        if inner.startswith('(') and match_paren(inner, 0) == len(inner) - 1:
            inner = inner[1:-1]
        return inner
    m = re.match(r'^(.*?)\s(==|!=|<=|>=|<|>)\s(.*)$', c)
    if m and '(' not in m.group(2):
        return '%s %s %s' % (m.group(1), NEG[m.group(2)], m.group(3))
    return '!' + c if re.match(r'^[\w\->\.\[\]]+$', c) else '!(' + c + ')'


def match_paren(s, i):
    d = 0
    for k in range(i, len(s)):
        if s[k] == '(':
            d += 1
        elif s[k] == ')':
            d -= 1
            if d == 0:
                return k
    return -1


def m_swap_ifelse(seg):
    out = []
    for m in re.finditer(r'\n(\s+)if \(', seg):
        ind = m.group(1)
        p = m.end() - 1
        q = match_paren(seg, p)
        if q < 0:
            continue
        cond = seg[p + 1:q]
        rest = seg[q + 1:]
        if not rest.startswith(' {'):
            continue
        b1 = q + 2
        e1 = match_brace(seg, b1)
        if e1 < 0:
            continue
        if not seg[e1 + 1:].startswith(' else {'):
            continue
        b2 = e1 + 7
        e2 = match_brace(seg, b2)
        if e2 < 0:
            continue
        A = seg[b1 + 1:e1]
        B = seg[b2 + 1:e2]
        new = '\n%sif (%s) {%s} else {%s}' % (ind, negate(cond), B, A)
        out.append((m.start(), e2 + 1, new))
    return out


def m_swap_adjacent(seg):
    out = []
    lines = seg.split('\n')
    pos = 0
    offs = []
    for l in lines:
        offs.append(pos)
        pos += len(l) + 1
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        if not a.strip().endswith(';') or not b.strip().endswith(';'):
            continue
        ia = len(a) - len(a.lstrip())
        ib = len(b) - len(b.lstrip())
        if ia != ib:
            continue
        if any(k in a for k in ('return', 'break', 'case ')) or any(k in b for k in ('return', 'break', 'case ')):
            continue
        out.append((offs[i], offs[i + 1] + len(b), b + '\n' + a))
    return out


DECL_RE = re.compile(r'^(\s+)((?:unsigned |const )?[A-Za-z_]\w*(?: \*+| )\s*\**)(\w+);$')


def m_dead_assign(seg):
    out = []
    lines = seg.split('\n')
    pos = 0
    for l in lines:
        m = DECL_RE.match(l)
        if m and m.group(2).split()[0] not in ('return', 'goto'):
            ty = m.group(2)
            if '*' in ty or ty.strip() in ('int', 'unsigned int', 'short', 'char', 'unsigned char', 'float'):
                out.append((pos, pos + len(l), l + '\n' + m.group(1) + m.group(3) + ' = 0;'))
        pos += len(l) + 1
    return out


def m_addr_taken(seg):
    out = []
    lines = seg.split('\n')
    pos = 0
    for l in lines:
        m = re.match(r'^(\s+)([A-Z]\w*) (\w+);$', l)
        if m:
            out.append((pos, pos + len(l), l + '\n%s%s *pk_%s = &%s;' % (m.group(1), m.group(2), m.group(3), m.group(3))))
        pos += len(l) + 1
    return out


def m_truth(seg):
    out = []
    for m in re.finditer(r'if \((!?)([\w\->\.\[\]\*]+)\)', seg):
        neg, x = m.group(1), m.group(2)
        new = 'if (%s %s 0)' % (x, '==' if neg else '!=')
        out.append((m.start(), m.end(), new))
    for m in re.finditer(r'if \(([\w\->\.\[\]\*]+) (==|!=) 0\)', seg):
        new = 'if (%s%s)' % ('!' if m.group(2) == '==' else '', m.group(1))
        out.append((m.start(), m.end(), new))
    return out


def m_float_inplace(seg):
    return [(m.start(), m.end(), '((float *)%s)[%s]' % (m.group(1), m.group(2))) for m in re.finditer(r'\(float\)(\w+)\[(\d+)\]', seg)]


def m_operand_local(seg):
    out = []
    lines = seg.split('\n')
    pos = 0
    n = 0
    for l in lines:
        st = l.strip()
        if st.endswith(';') and not st.startswith(('int ', 'float ', 'if', 'return', 'for')):
            for m in re.finditer(r'(?<![\w\)\]])\*([a-z]\w?)\b', l):
                ind = l[:len(l) - len(l.lstrip())]
                v = 'ol%d' % (abs(hash((l, m.start()))) % 100000)
                nl = l[:m.start()] + v + l[m.end():]
                out.append((pos, pos + len(l), '%sint %s = *%s;\n%s' % (ind, v, m.group(1), nl)))
        pos += len(l) + 1
    return out


def m_merge_res(seg):
    out = []
    for m in re.finditer(r'\n(\s+)s->res = ([^;]+);\n\1s->res2 = \2;', seg):
        out.append((m.start(), m.end(), '\n%ss->res2 = s->res = %s;' % (m.group(1), m.group(2))))
    return out


def m_swap_decl(seg):
    out = []
    lines = seg.split('\n')
    pos = 0
    offs = []
    for l in lines:
        offs.append(pos)
        pos += len(l) + 1
    for i in range(len(lines) - 1):
        if DECL_RE.match(lines[i]) and DECL_RE.match(lines[i + 1]):
            out.append((offs[i], offs[i + 1] + len(lines[i + 1]), lines[i + 1] + '\n' + lines[i]))
    return out


def m_commute(seg):
    out = []
    for m in re.finditer(r'(?<![\w\)\]\.>])([\w\->\.\[\]\*]+) (\+|\*|==|!=|&|\|) ([\w\->\.\[\]\*]+)(?![\w\(\[])', seg):
        a, op, b = m.group(1), m.group(2), m.group(3)
        if a == b or a.endswith('->') or op in ('&', '|') and (a.startswith('*') or b.startswith('*')):
            continue
        before = seg[:m.start()].rstrip()
        after = seg[m.end():].lstrip()
        if not (before.endswith(('(', '=', ',', 'return')) or before == '') or not after.startswith((')', ';', ',')):
            continue
        out.append((m.start(), m.end(), '%s %s %s' % (b, op, a)))
    return out


def m_split_init(seg):
    out = []
    for m in re.finditer(r'\n(\s+)((?:unsigned |const )?[A-Za-z_]\w*(?: \*+| )\s*\**)(\w+) = ([^;]+);', seg):
        out.append((m.start(), m.end(), '\n%s%s%s;\n%s%s = %s;' % (m.group(1), m.group(2), m.group(3), m.group(1), m.group(3), m.group(4))))
    return out


def m_compound(seg):
    out = []
    for m in re.finditer(r'([\w\->\.\[\]]+) (\+|-|\||&)= ([^;]+);', seg):
        out.append((m.start(), m.end(), '%s = %s %s %s;' % (m.group(1), m.group(1), m.group(2), m.group(3))))
    for m in re.finditer(r'([\w\->\.\[\]]+) = \1 (\+|-|\||&) ([^;]+);', seg):
        out.append((m.start(), m.end(), '%s %s= %s;' % (m.group(1), m.group(2), m.group(3))))
    return out


def m_ternary(seg):
    out = []
    for m in re.finditer(r'\n(\s+)if \(([^\n]+)\) (\w+) = ([^;\n]+);\n\1else \3 = ([^;\n]+);', seg):
        out.append((m.start(), m.end(), '\n%s%s = (%s) ? %s : %s;' % (m.group(1), m.group(3), m.group(2), m.group(4), m.group(5))))
    for m in re.finditer(r'\n(\s+)(\w+) = \(([^\n]+)\) \? ([^:\n]+) : ([^;\n]+);', seg):
        out.append((m.start(), m.end(), '\n%sif (%s) %s = %s;\n%selse %s = %s;' % (m.group(1), m.group(3), m.group(2), m.group(4), m.group(1), m.group(2), m.group(5))))
    return out


def m_rename(seg):
    out = []
    names = set(re.findall(r'\b(?:int|float|unsigned int|char|short) \**(\w+)(?: =|;)', seg))
    for n in names:
        if len(n) > 8:
            continue
        for new in ('a' + n, 'z' + n):
            if re.search(r'\b%s\b' % new, seg):
                continue
            out.append((0, len(seg), re.sub(r'\b%s\b' % re.escape(n), new, seg)))
    return out


def m_braces(seg):
    out = []
    for m in re.finditer(r'\n(\s+)if \(([^\n]+)\) ([^{\n][^\n]*;)', seg):
        out.append((m.start(), m.end(), '\n%sif (%s) {\n%s    %s\n%s}' % (m.group(1), m.group(2), m.group(1), m.group(3), m.group(1))))
    return out




def m_chain(seg):
    out = []
    for m in re.finditer(r'\n(\s+)([\w\.\->\[\]]+) = ([^;\n]+);\n\1([\w\.\->\[\]]+) = \2;', seg):
        ind, a, e, b = m.groups()
        out.append((m.start(), m.end(), '\n%s%s = %s = %s;' % (ind, b, a, e)))
    for m in re.finditer(r'\n(\s+)([\w\.\->\[\]]+) = ([\w\.\->\[\]]+) = ([^;\n]+);', seg):
        ind, a, b, e = m.groups()
        out.append((m.start(), m.end(), '\n%s%s = %s = %s;' % (ind, b, a, e)))
    return out


def m_else_self(seg):
    out = []
    for m in re.finditer(r'\n(\s+)else if \([^\n]*\) ([\w\.\->]+) = [^;\n]+;(?!\n\s+else)', seg):
        ind, v = m.group(1), m.group(2)
        out.append((m.end(), m.end(), '\n%selse %s = %s;' % (ind, v, v)))
    return out


def m_hoist_decl(seg):
    out = []
    lines = seg.split('\n')
    offs = []
    pos = 0
    for l in lines:
        offs.append(pos)
        pos += len(l) + 1
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)([A-Z]\w*|int|float|unsigned int|void \*) (\w+);$', l)
        if not m:
            continue
        ind = len(m.group(1))
        for j in range(i - 1, -1, -1):
            lj = lines[j]
            if lj.strip() == '':
                continue
            if lj.rstrip().endswith('{') and len(lj) - len(lj.lstrip()) < ind:
                k = j - 1
                while k >= 0 and not (lines[k].rstrip().endswith('{') and len(lines[k]) - len(lines[k].lstrip()) < ind - 4):
                    k -= 1
                if k >= 0:
                    newl = ' ' * (ind - 4) + l.strip()
                    a = offs[i]
                    b = offs[i] + len(l) + 1
                    ins = offs[k + 1]
                    s2 = seg[:a] + seg[b:]
                    s2 = s2[:ins] + newl + '\n' + s2[ins:]
                    out.append((0, len(seg), s2))
                break
    return out


def m_operand_hoist(seg):
    out = []
    lines = seg.split('\n')
    offs = []
    pos = 0
    for l in lines:
        offs.append(pos)
        pos += len(l) + 1
    for i, l in enumerate(lines):
        for m in re.finditer(r's->pc\[(\d+)\]', l):
            ind = len(l) - len(l.lstrip())
            for j in range(i, -1, -1):
                lj = lines[j]
                mj = re.match(r'^(\s+)(?:else )?if \(', lj)
                if mj and (len(mj.group(1)) < ind or j == i):
                    if j == i and lj.strip().startswith('if (') and m.start() < l.index(')'):
                        break
                    k = j
                    while lines[k].lstrip().startswith('else') and k > 0:
                        k -= 1
                    ii = ' ' * (len(lines[k]) - len(lines[k].lstrip()))
                    name = 'op%s_%d' % (m.group(1), i)
                    s2 = seg[:offs[i] + m.start()] + name + seg[offs[i] + m.end():]
                    s2 = s2[:offs[k]] + '%sint %s = s->pc[%s];\n' % (ii, name, m.group(1)) + s2[offs[k]:]
                    out.append((0, len(seg), s2))
                    break
    return out


MUTS = [m_swap_ifelse, m_swap_adjacent, m_dead_assign, m_addr_taken, m_truth, m_float_inplace, m_operand_local, m_merge_res, m_swap_decl, m_commute, m_split_init, m_compound, m_ternary, m_rename, m_braces, m_chain, m_else_self, m_hoist_decl, m_operand_hoist]
WEIGHTS = [4, 4, 2, 2, 2, 1, 2, 1, 3, 2, 2, 1, 1, 1, 1, 2, 1, 2, 2]

def mutate(src, name, bad, rng):
    blocks = case_blocks(src, name)
    regions = [blocks[c] for c in bad if c in blocks]
    if not regions or rng.random() < 0.1:
        f = find_func(src, name)
        regions = [(f, match_brace(src, f))]
    for _ in range(20):
        p, q = rng.choice(regions)
        seg = src[p:q]
        fn = rng.choices(MUTS, WEIGHTS)[0]
        cands = fn(seg)
        if cands:
            a, b, new = rng.choice(cands)
            return src[:p] + seg[:a] + new + seg[b:] + src[q:], fn.__name__
    return None, None


def worker(args):
    wid, name, flags, src0, header, seconds, seed, outdir, shared = args
    import lmrun
    wd = os.path.join(os.environ.get('TMPDIR', '/tmp'), 'climb', '%s_w%d' % (name, wid))
    os.makedirs(wd, exist_ok=True)
    lmrun.WORK = wd
    os.environ['TMPDIR'] = wd
    tgt = Target(name)
    rng = random.Random(seed)
    cur = src0
    r = compile_score(tgt, header + cur, flags, 'c')
    if r is None:
        return None
    best, bad, perfect = r
    cur_score = best
    t0 = time.time()
    tries = 0
    last_imp = 0
    while time.time() - t0 < seconds:
        if tries - last_imp > 400:
            last_imp = tries
            for fn in os.listdir(outdir):
                if fn.startswith(name + '.best.w') and fn.endswith('.txt'):
                    other = open(os.path.join(outdir, fn)).read()
                    r2 = compile_score(tgt, header + other, flags, 'c')
                    if r2 and r2[0] > cur_score:
                        cur, cur_score, bad = other, r2[0], r2[1]
        cand, mname = mutate(cur, name, bad, rng)
        if cand is None:
            continue
        tries += 1
        r = compile_score(tgt, header + cand, flags, 'c')
        if r is None:
            continue
        sc, nbad, perf = r
        if perf:
            open(os.path.join(outdir, '%s.MATCH.w%d.txt' % (name, wid)), 'w').write(header + cand)
            return ('MATCH', sc, wid)
        if sc > cur_score or (sc == cur_score and rng.random() < 0.3):
            if sc > cur_score:
                last_imp = tries
            cur, cur_score, bad = cand, sc, nbad
            if sc > best:
                best = sc
                open(os.path.join(outdir, '%s.best.w%d.txt' % (name, wid)), 'w').write(header + cur)
                with open(os.path.join(outdir, '%s.log' % name), 'a') as fh:
                    fh.write('%s w%d %d/%d %s tries=%d\n' % (time.strftime('%H:%M:%S'), wid, sc, len(tgt.A), mname, tries))
    return ('DONE', best, wid)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file')
    ap.add_argument('--seconds', type=int, default=3600)
    ap.add_argument('--workers', type=int, default=3)
    ap.add_argument('--out', default=os.path.join(os.environ.get('TMPDIR', '/tmp'), 'climb_out'))
    a = ap.parse_args()
    text = open(a.file).read()
    first = text.split('\n', 1)[0]
    m = re.match(r'//== (\w+)(?: (CPP|XC))?', first)
    name, flags = m.group(1), m.group(2) or 'C'
    body = text.split('\n', 1)[1]
    os.makedirs(a.out, exist_ok=True)
    jobs = [(i, name, flags, body, '', a.seconds, 1000 + i, a.out, None) for i in range(a.workers)]
    with mp.Pool(a.workers) as pool:
        for res in pool.imap_unordered(worker, jobs):
            print(res, flush=True)
            if res and res[0] == 'MATCH':
                pool.terminate()
                break


if __name__ == '__main__':
    main()
