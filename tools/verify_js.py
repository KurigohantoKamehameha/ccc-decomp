#!/usr/bin/env python3
import glob
import json
import re
import sys

sys.path.insert(0, 'tools')
from target import lines_of

import matches
M = matches.load()
files = sys.argv[1:] or sorted(p for p in M if p.endswith('.cpp'))
jobs = []
for f in files:
    src = open(f).read()
    jobs.append({'file': f, 'target': lines_of('%08X' % M[f][0]), 'src': src})
print('const J = %s;\nconst R = {};\nfor (const j of J) { const r = (await ccMatch(j.target, [j.src]))[0]; '
      'R[j.file] = r.error ? "ERR " + r.error.slice(0, 200) : (r.match ? "MATCH" : r.mismatches + " " + r.first.slice(0, 3).join(" ; ")); }\n'
      'JSON.stringify(R)' % json.dumps(jobs))
