#!/usr/bin/env python3
"""Build a harness snippet from a batch file of candidate sources.

usage: batch_js.py BATCH.py > snippet.js
BATCH.py defines CANDS = {"func_name": ["src variant 1", ...], ...} and optional PRE (common
header prepended to every variant). The snippet reports, per function, the index of the
first matching variant or the best mismatch.
"""
import json
import runpy
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

b = runpy.run_path(sys.argv[1])
pre = b.get('PRE', '')
jobs = [{'f': f, 't': lines_of(f), 's': [pre + v for v in vs]} for f, vs in b['CANDS'].items()]
print('const J=%s;const R={};for(const j of J){const rs=await ccMatch(j.t,j.s,"-O2 -Xc=cp");'
      'const k=rs.findIndex(r=>r.match);R[j.f]=k>=0?"MATCH v"+k:rs.map(r=>r.error?"ERR "+r.error.slice(0,150):r.mismatches+": "+r.first.slice(0,2).join(" ; ")).join(" || ");}'
      'JSON.stringify(R)' % json.dumps(jobs, separators=(',', ':')))
