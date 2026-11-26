#!/usr/bin/env python3
"""Re-check every matched library source (src/cri) with each Sony psp-gcc.

usage: gccverify.py [DIR]   -> per compiler: how many sources still match exactly.
"""
import base64
import glob
import json
import os
import re
import subprocess
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lm  # noqa: E402

d = sys.argv[1] if len(sys.argv) > 1 else 'src/cri'
addrs = lm.sym_addrs()
files = sorted(glob.glob(d + '/*.c*'))
for cc in os.environ.get('VERIFY_CCS', 'gcc171 gcc131 gcc33').split():
    jobs = []
    for p in files:
        head = open(p).readline()
        if not os.environ.get('ALL') and ('tools/gcc33' in head) != (cc == 'gcc33'):
            continue
        f = os.path.splitext(os.path.basename(p))[0]
        src = open(p).read().split('*/\n', 1)[1]
        opts = re.search(r'\) (-[^.]*)\. \*/', open(p).read()).group(1)
        ws, vram, names = lm.func_words(f)
        names.update(re.findall(r'\b[A-Za-z_]\w*\b', src))
        jobs.append({'f': f, 'words': ws, 'vram': vram, 'srcs': ['//FLAGS:%s %s %s\n%s' % (cc, opts, os.environ.get('EXTRA_' + cc, ''), src)],
                     'addrs': {n: addrs.get(n, int(n[2:], 16) if re.match(r'D_[0-9A-F]{8}$', n) else None) for n in names if n in addrs or re.match(r'D_[0-9A-F]{8}$', n)}})
    job = base64.b64encode(zlib.compress(json.dumps({'flags': cc, 'jobs': jobs}).encode())).decode()
    env = dict(os.environ, WORK='/tmp/gccv', GCC_DIR=os.environ.get('GCC_DIR', '/tmp/pspgcc'))
    out = subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), 'lmrun.py')], input=job,
                         capture_output=True, text=True, env=env).stdout.splitlines()
    bad = [l.split(':')[0] for l in out if not l.endswith(': M0')]
    print(cc, len(jobs) - len(bad), '/', len(jobs), 'match', ('; differ: ' + ' '.join(bad[:12])) if bad else '')
