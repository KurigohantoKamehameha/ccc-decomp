import sys, os, glob, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gh2c
from m2cfix2 import loopguard3

GH_DIR = os.environ.get('GH_DIR', '/mnt/d/CCC/ghidra_out3')
a2n = gh2c.load_names()
sigs = gh2c.load_sigs(os.path.join(GH_DIR, 'sigs.txt'))
done = set()
for line in open(os.path.join(gh2c.ROOT, 'symbols', 'matches.tsv')):
    p = line.split('\t')
    if len(p) > 1:
        try:
            done.add(int(p[1], 16))
        except ValueError:
            pass
n2a = {v: k for k, v in a2n.items()}
game = lambda a: a < 0x0896E000 or 0x0899EFF8 <= a < 0x089A67AC
only = set(os.environ.get('GH_ONLY', '').split()) - {''}
CANDS = {}
for f in sorted(glob.glob(os.path.join(GH_DIR, 'c', '*.c'))):
    n = os.path.basename(f)[:-2]
    a = n2a.get(n)
    if a is None or a in done or not game(a) or (only and n not in only):
        continue
    text = open(f).read()
    plain = gh2c.gh_to_c(n, text, sigs, a2n, merge=False)
    merged = gh2c.gh_to_c(n, text, sigs, a2n)
    CANDS[n] = list(dict.fromkeys([plain, merged, loopguard3(plain), loopguard3(merged)]))
if __name__ == '__main__':
    print(len(CANDS))
