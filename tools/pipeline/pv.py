import glob
import os
import re
import sys

sys.path.insert(0, '/home/claude/ccc-decomp/tools')
import matches

done = matches.addresses()
labels = {}
for n, a in re.findall(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', open('/home/claude/ccc-decomp/asm/0.s').read(), re.M):
    labels[int(a, 16)] = n
CANDS = {}
for f in glob.glob(os.environ.get('PV_DIR', '/opt/game/p2r/results') + '/*.c'):
    n = os.path.basename(f)[:-2]
    a = int(n[-8:], 16)
    if a in done or a not in labels:
        continue
    s = re.sub(r'\b%s\b' % n, labels[a], open(f).read())
    CANDS[labels[a]] = ['extern "C" {\n' + s + '\n}\n', s]
