import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches
import re
from prune import prune
import guard
import subprocess

LABELS = {}
for f in [os.path.join(matches.ROOT, 'asm', '0.s')] + [os.path.join(matches.ROOT, 'asm', 'data', x) for x in os.listdir(os.path.join(matches.ROOT, 'asm', 'data'))]:
    for n, a in re.findall(r'^[gd]label (\w+)\n\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})', open(f).read(), re.M):
        LABELS.setdefault(int(a, 16), n)


def rename_refs(s):
    def sub(m):
        lab = LABELS.get(int(m.group(1), 16), m.group(0))
        if lab != m.group(0) and re.search(r'\b%s\b' % re.escape(lab), s):
            return m.group(0)
        return lab
    return re.sub(r'\b(?:func|D)_([0-9A-F]{8})\b', sub, s)

dest = os.environ.get('SAVE_DIR', 'src')
rows = matches.load()
have = {os.path.splitext(os.path.basename(p))[0] for p in rows}
addrs = {v[0] for v in rows.values()}
new = []
for d in sys.argv[1:]:
    tsv = os.path.join(d, 'matches.tsv')
    if not os.path.exists(tsv):
        continue
    for line in open(tsv):
        name, a, comp, opts = line.rstrip('\n').split('\t')
        stem = os.path.splitext(name)[0]
        if stem in have or int(a, 16) in addrs or not os.path.exists(os.path.join(d, name)):
            continue
        lab = LABELS.get(int(a, 16), stem)
        name = lab + os.path.splitext(name)[1] if stem.startswith('func_') else name
        rel = os.path.join(dest, name)
        text = prune(rename_refs(open(os.path.join(d, stem + os.path.splitext(name)[1])).read()))
        issues = [x for x in guard.problems(os.path.join(matches.ROOT, rel), text) if not x.endswith(': comment')]
        if issues:
            print('REJECTED ' + '; '.join(issues), file=sys.stderr)
            continue
        open(os.path.join(matches.ROOT, rel), 'w').write(text)
        if any(x.endswith(': comment') for x in guard.problems(os.path.join(matches.ROOT, rel), text)):
            subprocess.run([sys.executable, os.path.join(matches.ROOT, 'tools', 'strip_comments.py'), os.path.join(matches.ROOT, rel)])
        rows[rel] = (int(a, 16), comp, opts)
        have.add(stem)
        addrs.add(int(a, 16))
        new.append(rel)
matches.save(rows)
for p in new:
    print(p)
