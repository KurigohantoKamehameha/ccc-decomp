import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import climb, lmrun
f = sys.argv[1]
text = open(f).read()
hdr, body = text.split('\n', 1)
m = re.match(r'//== (\w+)(?: (CPP|XC))?', hdr)
name, fl = m.group(1), m.group(2) or 'C'
lmrun.WORK = os.path.join(os.environ.get('TMPDIR', '/tmp'), 'climb', 'ctl_' + name)
os.makedirs(lmrun.WORK, exist_ok=True)
tg = climb.Target(name)
base = climb.compile_score(tg, body, fl, 'c')
print('base', base[0], len(tg.A), base[1])
fdef = re.search(r'\n(extern "C" )?int \*%s\(' % name, body)
VARS = ['alias', 'callmod', 'constp', 'copyp', 'fcm', 'flow', 'inllev', 'mopt', 'reg', 'sched', 'unroll', 'xopt', 'zone', 'deadstore', 'relaxalias', 'bindreg', 'sinllev', 'onetrip', 'retpts', 'branchless', 'ivrep', 'fltfold', 'overalign', 'prefetch', 'ptrvol', 'restrict', 'fltacc', 'cmul', 'divide', 'safeintr', 'recursive', 'join']
for v in VARS:
    row = []
    for val in range(0, 5):
        src = body[:fdef.start()] + '\n#pragma control %s=%d' % (v, val) + body[fdef.start():]
        r = climb.compile_score(tg, src, fl, 'c')
        row.append('%d:%s%s' % (val, r[0] if r else '-', '*' if r and r[2] else ''))
    print(v, ' '.join(row), flush=True)
