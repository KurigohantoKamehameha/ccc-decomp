import re, sys, os, itertools
sys.argv = ['x']
d = __import__('runpy').run_path('/opt/game/twins.py')
lm = d['lm']; rabbitizer = d['rabbitizer']
miss = set(l.strip().split(':')[0] for l in open('/opt/game/miss1.txt'))
print('miss', len(miss), list(miss)[:2], file=sys.stderr)
def imms(n):
    out = []
    for w in lm.func_words(n)[0]:
        i = rabbitizer.Instruction(w)
        out.append(i.getProcessedImmediate() if i.hasOperandAlias(rabbitizer.OperandType.cpu_immediate) or i.isIType() else None)
    return out
C = {}
for n in miss:
    for s in d['CANDS'].get(n, []):
        # twin name: the function defined in s is n already; recover twin by opcode sig
        pass
# need the twin name: rebuild pairs
src = d['src']; groups = d['groups']
for g, v in groups.items():
    done = [(x, a) for x, a in v if a in src]
    for n, a in v:
        if n not in miss or not done: continue
        tn = done[0][0]
        wi, ti = imms(n), imms(tn)
        pairs = {(t, w) for w, t in zip(wi, ti) if w is not None and t is not None and w != t}
        deltas = sorted({w - t for t, w in pairs})
        for s in d['CANDS'][n][:1]:
            lits = sorted({int(x, 16) for x in re.findall(r'\b0x([0-9A-Fa-f]+)\b', s)})
            vs = []
            def sub(s, f):
                return re.sub(r'\b0x([0-9A-Fa-f]+)\b', lambda m: hex(f(int(m.group(1), 16))).upper().replace('0X', '0x'), s)
            # direct literal substitution of twin immediates by target immediates
            mp = dict(pairs)
            vs.append(sub(s, lambda L: mp.get(L, L)))
            for dl in deltas:
                for L in lits:
                    vs.append(sub(s, lambda x, L=L, dl=dl: x + dl if x == L else x))
                    vs.append(sub(s, lambda x, L=L, dl=dl: x + dl if x >= L else x))
            C[n] = vs[:120]
CANDS = C
print('cands2', len(C), file=sys.stderr)
