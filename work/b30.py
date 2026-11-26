import runpy
B = runpy.run_path('work/b27.py'); C = B['CANDS']; O = B['O']; X = B['X']
CANDS = {
 'func_0890776C': ['struct F { int f0; int f4; };\n' + X + v for v in [
   'F* func_0890776C(F* f){ f->f0 = 0; f->f4 = -1; return f; }',
   'F* func_0890776C(F* f){ int m = -1; f->f0 = 0; f->f4 = m; return f; }',
   'F* func_0890776C(F* f){ f->f4 = -1; f->f0 = 0; return f; }']],
 'func_089078BC': ['struct E { char p[0x28]; short id; char p2[0x26]; };\nstruct T { int a; int n; int b; E* e; };\nstruct R { T* f0; };\n' + X + v for v in [
   'int func_089078BC(R* r, int id){ T* t; E* e; int n; int i; if (id == -1) return -1; t = r->f0; e = t->e; n = t->n; for (i = 0; i < n; i++, e++) { if (e->id == id) return i; } return -1; }',
   'int func_089078BC(R* r, int id){ int i; if (id == -1) return -1; { T* t = r->f0; E* e = t->e; int n = t->n; for (i = 0; i < n; i++, e++) { if (e->id == id) return i; } } return -1; }',
   'int func_089078BC(R* r, int id){ int i; E* e; if (id == -1) return -1; e = r->f0->e; for (i = 0; i < r->f0->n; i++, e++) { if (e->id == id) return i; } return -1; }',
   'int func_089078BC(R* r, int id){ int i; if (id == -1) return -1; for (i = 0; i < r->f0->n; i++) { if (r->f0->e[i].id == id) return i; } return -1; }']],
 'func_089017EC': runpy.run_path('work/b28.py')['CANDS']['func_089017EC'] + [C['func_089017EC'][0], C['func_089017EC'][1]],
}
