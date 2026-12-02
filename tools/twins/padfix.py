import json, os, re, itertools
best = json.load(open(os.environ.get('PF_BEST', '/tmp/xb3.json')))
miss = {}
for l in open(os.environ.get('PF_MISS', '/tmp/xm3.txt')):
    m = re.match(r'(func_\w+): v\d+ (\d+): (.*)', l.strip())
    if m and int(m.group(2)) <= 8: miss[m.group(1)] = m.group(3)
OFF = re.compile(r'want \S+\s+.*?(-?0x[0-9A-Fa-f]+|-?\d+)\(\$\w+\) \| got \S+\s+.*?(-?0x[0-9A-Fa-f]+|-?\d+)\(\$\w+\)')
IMM = re.compile(r'want (?:ori|addiu|li)\s+\$\w+, \$\w+, (-?0x[0-9A-Fa-f]+|-?\d+) \| got (?:ori|addiu|li)\s+\$\w+, \$\w+, (-?0x[0-9A-Fa-f]+|-?\d+)')
def bounds(src):
    out = []
    for sm in re.finditer(r'\b(?:struct|class)\s+\w*\s*(?::[^{]*)?\{', src):
        depth, i = 1, sm.end()
        while i < len(src) and depth:
            depth += {'{': 1, '}': -1}.get(src[i], 0); i += 1
        body_start, body_end = sm.end(), i
        for bm in re.finditer(r'\[([^\[\]]+)\]', src[body_start:body_end]):
            out.append((body_start + bm.start(1), body_start + bm.end(1)))
    return out
def shift(src, spans, deltas):
    s = src
    for (a, b), d in sorted(zip(spans, deltas), reverse=True):
        if d: s = s[:a] + '(%s) %s %d' % (s[a:b], '+' if d > 0 else '-', abs(d)) + s[b:]
    return s
C = {}
for n, diff in miss.items():
    if n not in best: continue
    sc, src = best[n][0], best[n][1]
    V = []
    deltas = set()
    for p in diff.split(' ; '):
        m = OFF.search(p)
        if m: deltas.add(int(m.group(1), 0) - int(m.group(2), 0))
    sp = bounds(src)
    for d in deltas:
        if d == 0: continue
        for k in range(len(sp)):
            dl = [0] * len(sp); dl[k] = d; V.append(shift(src, sp, dl))
            if k + 1 < len(sp): dl[k + 1] = -d; V.append(shift(src, sp, dl))
    body = src[src.rfind(n + '('):]
    head = src[:len(src) - len(body)]
    for p in diff.split(' ; '):
        m = IMM.search(p)
        if not m: continue
        want, got = int(m.group(1), 0), int(m.group(2), 0)
        for f in {str(got), hex(got), hex(got).upper().replace('0X', '0x')}:
            pat = r'(?<![\w.])%s(?![\w.])' % re.escape(f)
            for mm in re.finditer(pat, body):
                V.append(head + body[:mm.start()] + str(want) + body[mm.end():])
            if re.search(pat, body): V.append(head + re.sub(pat, str(want), body))
    if V: C[n] = list(dict.fromkeys(V))[:60]
CANDS = C
import sys; print(len(C), 'functions', sum(len(v) for v in C.values()), 'variants', file=sys.stderr)
