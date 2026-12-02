"""twins.py candidates with differing immediates substituted: for every position where the
matched twin and the target differ only in an immediate, rewrite that literal in the source."""
import runpy, re, sys, io, contextlib
with contextlib.redirect_stderr(io.StringIO()):
    d = runpy.run_path('/home/claude/ccc-decomp/tools/twins/twins.py')
lines_of, groups, src = d['lines_of'], d['groups'], d['src']
IMM = re.compile(r'(-?0x[0-9A-Fa-f]+|-?\b\d+\b)(?![\w(])')
def imms(n):
    out = []
    for l in lines_of(n):
        l = re.sub(r'%(hi|lo)\([^)]*\)|\. \+ 4 \+ \([^)]*\)|\(\$\w+\)|\$\w+', '', l.split(None, 1)[1] if ' ' in l.strip() else '')
        out.append([int(x, 0) for x in IMM.findall(l)])
    return out
def forms(v):
    f = {str(v), hex(v), hex(v).upper().replace('0X', '0x')}
    return f
C = {}
for g, v in groups.items():
    done = [(n, a) for n, a in v if a in src]
    if not done: continue
    for n, a in v:
        if a in src: continue
        for tn, ta in done[:2]:
            ren = {}
            for x, y in zip(imms(tn), imms(n)):
                for p, q in zip(x, y):
                    if p != q:
                        if ren.get(p, q) != q: ren = None; break
                        ren[p] = q
                if ren is None: break
            if not ren: continue
            for s in d['CANDS'].get(n, []):
                t = s
                for p, q in ren.items():
                    for pf in forms(p):
                        t = re.sub(r'(?<![\w.])%s(?![\w.])' % re.escape(pf), '@@%d@@' % q, t)
                    for pp in (p - 1, p + 1):  # n+1 written as n, compares written off by one
                        pass
                t = re.sub(r'@@(-?\d+)@@', lambda m: hex(int(m.group(1))) if abs(int(m.group(1))) > 9 else m.group(1), t)
                if t != s: C.setdefault(n, []).append(t)
CANDS = C
print(len(C), 'candidates', file=sys.stderr)
