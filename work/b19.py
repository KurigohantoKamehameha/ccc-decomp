import runpy
B = runpy.run_path('work/b18.py')
M, X = B['M'], B['X']
conds = {'func_088F5B60': ('(m->e18[i].f2C & 0x40) && m->e18[i].f28 == id', 'int id'),
         'func_088F5BC0': ('!(m->e18[i].f2C & 0x40) && (short)m->e18[i].f28 == id', 'int id'),
         'func_088F5C2C': ('m->e18[i].f50 != -1 && !(m->e18[i].f2C & 0x40) && id == (short)m->e18[i].f50', 'int id'),
         'func_088F5CA0': ('!(m->e18[i].f2C & 0x40) && (m->e18[i].f28 >> 16) == id', 'int id')}
CANDS = {}
for f, (c, sig) in conds.items():
    vs = []
    for s in (sig, sig.replace('int', 'short')):
        vs.append(M + X + 'E96* %s(Mdl* m, %s){ int i; int n = m->nC; for (i = 0; i < n; i++) { if (%s) return &m->e18[i]; } return 0; }' % (f, s, c))
        vs.append(M + X + 'E96* %s(Mdl* m, %s){ int i; for (i = 0; i < m->nC; i++) { if (%s) return &m->e18[i]; } return 0; }' % (f, s, c))
        ce = c.replace('m->e18[i].', 'e->')
        vs.append(M + X + 'E96* %s(Mdl* m, %s){ int i; int n = m->nC; for (i = 0; i < n; i++) { E96* e = &m->e18[i]; if (%s) return &m->e18[i]; } return 0; }' % (f, s, ce))
    CANDS[f] = vs
O = 'struct O { char pad[0x160]; char m160[0x80]; char m1E0[4]; };\n' + X + 'void func_088F3620(O*, void*);\n' + X + 'void func_088F5740(void*, void*, void*, int, float);\n'
CANDS['func_088F3584'] = [O + X + v for v in [
 'void func_088F3584(O* o, void* a, float t){ O* p = o; func_088F3620(p, a); func_088F5740(a, p->m1E0, p->m160, 1, t); }',
 'void func_088F3584(O* o, void* a, float t){ func_088F3620(o, a); func_088F5740(a, &o->m1E0, &o->m160, 1, t); }',
 'void func_088F3584(O* o, void* a, float t){ void* b = a; func_088F3620(o, b); func_088F5740(b, o->m1E0, o->m160, 1, t); }',
 'void func_088F3584(O* o, void* a, float t){ func_088F3620(o, a); { char* x = o->m1E0; char* y = o->m160; func_088F5740(a, x, y, 1, t); } }']]
