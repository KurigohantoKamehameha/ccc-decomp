#!/usr/bin/env python3
import glob
import os
import subprocess
import sys

cands = {}
for d in glob.glob('/tmp/gperm/w/*'):
    f = os.path.basename(d)
    if glob.glob('src/cri/%s.*' % f):
        continue
    zero = sorted(glob.glob(os.path.join(d, 'output-0-*/source.c')))
    if zero:
        cands[f] = [open(z).read() for z in zero[:3]]
open('/tmp/gperm/collect.py', 'w').write('CANDS = %r\n' % cands)
print(len(cands), 'to collect')
if cands:
    subprocess.run([sys.executable, 'tools/gccmatch.py', 'src/cri', '/tmp/gperm/collect.py'],
                   env=dict(os.environ, LM_REGION='cri', GCC_FLAGSETS='gcc171 -O2 -G0'))
