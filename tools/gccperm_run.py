#!/usr/bin/env python3
"""Run decomp-permuter on CRI near misses with Sony psp-gcc, in the workspace.

usage: gccperm_run.py BEST.json MAXDIFF SECONDS [PERMUTER_DIR]
For every function in BEST.json (from gccmatch.py) whose best draft is within MAXDIFF
instructions: tools/permprep.py prepares base.c/target.s, target.s is assembled with psp-as,
and the permuter runs for SECONDS. A score-0 output is re-checked with gccmatch.py and saved
to src/cri. Needs /tmp/gperm/compile.sh (cc1 -O2 -G0 + psp-as).
"""
import glob
import json
import re
import signal
import os
import subprocess
import sys
import tempfile

best = json.load(open(sys.argv[1]))
maxd, secs = int(sys.argv[2]), int(sys.argv[3])
perm = sys.argv[4] if len(sys.argv) > 4 else '/tmp/decomp-permuter'
G = '/tmp/pspgcc'
work = os.environ.get('PERM_WORK', '/tmp/gperm/w')
OUT = os.environ.get('PERM_OUT', 'src/cri')
os.makedirs(work, exist_ok=True)
TRIED = os.environ.get('PERM_TRIED', '/tmp/gperm/tried.txt')
tried = set(open(TRIED).read().split()) if os.path.exists(TRIED) else set()
todo = sorted((v[0], f) for f, v in best.items() if v[0] <= maxd and f not in tried and not glob.glob(OUT + '/%s.*' % f))
print(len(todo), 'functions')
for d, f in todo:
    src = best[f][1]
    # flags of the best draft (gccmatch.py records them): extra options beyond the base set
    if len(best[f]) > 2 and best[f][2].startswith('gcc33'):
        base = os.environ.get('PERM_BASE', '').split()
        os.environ['PERM_EXTRA'] = ' '.join(o for o in best[f][2].split()[1:] if o not in base)
        os.environ['GCC_FLAGSETS'] = best[f][2]
    tmp = tempfile.NamedTemporaryFile('w', suffix='.cpp', delete=False)
    if os.environ.get('PERM_CPP'):
        # expand macros/typedef headers (m2c drafts) so the permuter's C parser accepts them
        src = subprocess.run(['gcc', '-E', '-P', '-x', 'c', '-'], input=src, capture_output=True, text=True).stdout
    tmp.write(src)
    tmp.close()
    out = subprocess.run([sys.executable, 'tools/permprep.py', f, tmp.name, work], capture_output=True, text=True)
    fd = os.path.join(work, f)
    if not os.path.isdir(fd):
        print(f, 'prep failed', out.stderr[-200:])
        continue
    # this psp-as only knows numeric register names
    names = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
             's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
    ts = open(os.path.join(fd, 'target.s')).read()
    for i, n in enumerate(names):
        ts = re.sub(r'\$%s\b' % n, '$%d' % i, ts)
    open(os.path.join(fd, 'target.s'), 'w').write(ts)
    subprocess.run([G + '/1.3.1/bin/psp-as', os.path.join(fd, 'target.s'), '-o', os.path.join(fd, 'target.o')])
    os.system('cp %s %s/compile.sh' % (os.environ.get('PERM_COMPILE', '/tmp/gperm/compile.sh'), fd))
    open(os.path.join(fd, 'settings.toml'), 'w').write('func_name = "%s"\ncompiler_type = "gcc"\n' % f)
    # own process group, so the permuter's worker processes die with it at the time limit
    proc = subprocess.Popen([sys.executable, os.path.join(perm, 'permuter.py'), fd, '--stop-on-zero', '-j', os.environ.get('PERM_J', '2')],
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    try:
        proc.wait(timeout=secs)
    except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        proc.wait()
    zero = sorted(glob.glob(os.path.join(fd, 'output-0-*/source.c')))
    print(f, 'start diff', d, '->', 'ZERO' if zero else 'no', flush=True)
    open(TRIED, 'a').write(f + '\n')
    if zero:
        s = open(zero[0]).read()
        # plain C: gccmatch compiles sources without extern "C" with cc1
        bf = os.path.join(work, 'b_%s.py' % f)
        if os.environ.get('PERM_WRAP'):
            s = 'extern "C" {\n' + s + '\n}\n'
        open(bf, 'w').write('CANDS = %r\n' % {f: [s]})
        subprocess.run([sys.executable, 'tools/gccmatch.py', OUT, bf], env=dict(os.environ, LM_REGION=os.environ.get('LM_REGION', 'cri'), GCC_FLAGSETS=os.environ.get('GCC_FLAGSETS', 'gcc171 -O2 -G0')))
