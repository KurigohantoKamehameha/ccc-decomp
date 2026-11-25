#!/usr/bin/env python3
"""Emit a JS snippet that re-checks src/*.cpp against their targets with the in-page harness.

usage: verify_js.py [FILE.cpp ...]   (default: all of src/)
Each file's first line names its address ("/* 0x088046EC ..."); the target comes from asm/.
"""
import glob
import json
import re
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

files = sys.argv[1:] or sorted(glob.glob('src/*.cpp'))
jobs = []
for f in files:
    src = open(f).read()
    m = re.search(r'0x([0-9A-F]{8})', src)
    jobs.append({'file': f, 'target': lines_of(m.group(1)), 'src': src})
print('const J = %s;\nconst R = {};\nfor (const j of J) { const r = (await ccMatch(j.target, [j.src]))[0]; '
      'R[j.file] = r.error ? "ERR " + r.error.slice(0, 200) : (r.match ? "MATCH" : r.mismatches + " " + r.first.slice(0, 3).join(" ; ")); }\n'
      'JSON.stringify(R)' % json.dumps(jobs))
