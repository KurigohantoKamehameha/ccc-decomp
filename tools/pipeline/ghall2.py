import sys, os, glob, pickle, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gh2c
from m2cfix2 import loopguard3
a2n = pickle.load(open('/opt/game/a2n.pkl', 'rb'))
sigs = gh2c.load_sigs('/opt/ghidra_out2/sigs.txt')
game = lambda n: n.startswith('func_') and (int(n[5:], 16) < 0x0896E000 or 0x0899EFF8 <= int(n[5:], 16) < 0x089A67AC)
lo, hi = int(os.environ.get('LO', 0)), int(os.environ.get('HI', 10**6))
CANDS = {}
fs = sorted(glob.glob('/opt/ghidra_out2/c/func_*.c'))[lo:hi]
for f in fs:
    n = os.path.basename(f)[:-2]
    if not game(n): continue
    if os.path.exists('/home/claude/ccc-decomp/src/%s.cpp' % n) or os.path.exists('/home/claude/ccc-decomp/src/%s.c' % n): continue
    t = open(f).read()
    if 'in_' in t and re.search(r'\bin_\w+', t): pass
    s = gh2c.gh_to_c(n, t, sigs, a2n)
    CANDS[n] = list(dict.fromkeys([s, loopguard3(s)]))
if __name__ == '__main__': print(len(CANDS))
