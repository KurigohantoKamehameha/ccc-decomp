import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches

dest = os.environ.get('SAVE_DIR', 'src')
rows = matches.load()
have = {os.path.splitext(os.path.basename(p))[0] for p in rows}
new = []
for d in sys.argv[1:]:
    tsv = os.path.join(d, 'matches.tsv')
    if not os.path.exists(tsv):
        continue
    for line in open(tsv):
        name, a, comp, opts = line.rstrip('\n').split('\t')
        stem = os.path.splitext(name)[0]
        if stem in have or not os.path.exists(os.path.join(d, name)):
            continue
        rel = os.path.join(dest, name)
        shutil.copy(os.path.join(d, name), os.path.join(matches.ROOT, rel))
        rows[rel] = (int(a, 16), comp, opts)
        have.add(stem)
        new.append(rel)
matches.save(rows)
for p in new:
    print(p)
