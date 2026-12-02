import glob, os
C = {}
for f in glob.glob('/opt/game/p2r/results/*.c'):
    n = os.path.basename(f)[:-2]
    if os.path.exists('/home/claude/ccc-decomp/src/%s.cpp' % n) or os.path.exists('/home/claude/ccc-decomp/src/%s.c' % n): continue
    s = open(f).read()
    C[n] = ['extern "C" {\n' + s + '\n}\n', s]
CANDS = C
