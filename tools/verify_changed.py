import os
import subprocess
import sys
import collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches
import guard

ROOT = matches.ROOT
out = subprocess.check_output(['git', 'status', '--porcelain', '--', 'src'], cwd=ROOT, text=True)
paths = set()
for l in out.splitlines():
    p = l[3:].split(' -> ')[-1]
    if p.endswith(('.c', '.cpp')):
        paths.add(p)
paths |= set(sys.argv[1:])
rows = matches.load()
groups = collections.defaultdict(list)
for p in paths:
    if p in rows:
        groups[matches.flagset(rows[p][1], rows[p][2])].append(p)
bad = 0
for fs, ps in groups.items():
    subprocess.run(['rm', '-rf', '/tmp/vc_out'])
    env = dict(os.environ, VS_FLAGS=fs, VS_ONLY=' '.join(ps), GCC_FLAGSETS=fs,
               GCC_BEST='/tmp/vc_b.json', GCC_MISS='/tmp/vc_m.txt', GCC_WORK=os.environ.get('GCC_WORK', '/opt/sncw9'))
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'gccmatch.py'), '/tmp/vc_out', os.path.join(ROOT, 'tools', 'verify_src.py')],
                       cwd=ROOT, env=env, capture_output=True, text=True)
    last = (r.stdout.strip().splitlines() or ['?'])[-1]
    print(fs, len(ps), last)
    miss = [l for l in open('/tmp/vc_m.txt') if l.strip()]
    for l in miss:
        print('  MISS', l[:150].rstrip())
    bad += len(miss)
for p in sorted(paths):
    for x in guard.problems(os.path.join(ROOT, p)):
        print('  GUARD', x)
        bad += 1
sys.exit(1 if bad else 0)
