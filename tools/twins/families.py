"""Rank unmatched opcode-identical families by total bytes: one exact exemplar unlocks the family
through twins.py. Idea from lbp-psp-decomp's lbpfamilies.py (CC0)."""
import runpy, sys, io, contextlib
with contextlib.redirect_stderr(io.StringIO()):
    d = runpy.run_path('/home/claude/ccc-decomp/tools/twins/twins.py')
groups, src = d['groups'], d['src']
fam = []
for g, v in groups.items():
    if len(v) < 2 or any(a in src for _, a in v): continue
    fam.append((4 * len(g) * len(v), len(v), 4 * len(g), [n for n, _ in v]))
fam.sort(reverse=True)
print(len(fam), 'families,', sum(f[1] for f in fam), 'functions,', sum(f[0] for f in fam), 'bytes')
for t, k, sz, ns in fam[:int(sys.argv[1]) if len(sys.argv) > 1 else 40]:
    print('%6d B  %3d x %5d  %s' % (t, k, sz, ' '.join(ns[:4])))
