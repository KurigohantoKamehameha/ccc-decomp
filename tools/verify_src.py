import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches

ROOT = matches.ROOT
want = os.environ['VS_FLAGS']
only = set(os.environ.get('VS_ONLY', '').split())
a2n = {}
for m in re.finditer(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', open(os.path.join(ROOT, 'asm/0.s')).read(), re.M):
    a2n[int(m.group(2), 16)] = m.group(1)
CANDS = {}
for path, (a, comp, opts) in matches.load().items():
    if matches.flagset(comp, opts) != want or (only and path not in only):
        continue
    for n in filter(None, map(a2n.get, matches.every(a))):
        CANDS[n] = [open(os.path.join(ROOT, path)).read()]
