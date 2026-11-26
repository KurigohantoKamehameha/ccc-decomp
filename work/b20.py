import re
import runpy
B = runpy.run_path('work/b18.py')
M, X = B['M'], B['X']
CANDS = {}
for f, tmpl in {'func_088F5BC0': '!(m->e18[i].f2C & 0x40) && CAST(m->e18[i].f28) == id',
                'func_088F5C2C': 'm->e18[i].f50 != -1 && !(m->e18[i].f2C & 0x40) && id == CAST(m->e18[i].f50)'}.items():
    vs = []
    for cast in ['(short)(unsigned short)%s', '(short)(%s & 0xFFFF)', '(short)(unsigned int)(%s & 0xFFFF)', '(int)(short)(unsigned short)%s']:
        c = re.sub(r'CAST\((.*?)\)(?= ==|$)', lambda mm: cast % mm.group(1), tmpl) if False else None
        inner = tmpl.split('CAST(')[1].split(')')[0]
        c = tmpl.replace('CAST(%s)' % inner, cast % inner)
        for s in ('int id', 'short id'):
            vs.append(M + X + 'E96* %s(Mdl* m, %s){ int i; for (i = 0; i < m->nC; i++) { if (%s) return &m->e18[i]; } return 0; }' % (f, s, c))
    CANDS[f] = vs
