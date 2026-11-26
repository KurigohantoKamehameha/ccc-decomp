import runpy
B = runpy.run_path('work/b21.py'); X = B['X']; OBJ = B['OBJ']
T = 'struct E { int w[8]; int f20; };\nstruct T { int a; E* f4; int n8; };\nstruct Xo { char pad[0x14C]; float f14C; };\n' + X + 'void func_088FB5A0(Xo*, E*);\n'
CANDS = {
 'func_088F107C': [OBJ + X + v for v in [
   'int func_088F107C(O* o){ H* h; int t; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; t = h->h0; n = h->h2; switch (t) { case 0: case 1: return n * 2; case 2: return n * 2; case 3: return n * 4; } return 0; }',
   'int func_088F107C(O* o){ H* h; if (!(o->f0 & 4)) return 0; h = o->f14->fC; switch (h->h0) { case 0: case 1: return h->h2 + h->h2; case 2: return h->h2 * 2; case 3: return h->h2 << 2; default: return 0; } }',
   'int func_088F107C(O* o){ if (o->f0 & 4) { H* h = o->f14->fC; switch (h->h0) { case 0: case 1: return h->h2 * 2; case 2: return h->h2 * 2; case 3: return h->h2 * 4; } } return 0; }',
   'int func_088F107C(O* o){ if (o->f0 & 4) { H* h = o->f14->fC; int n = h->h2; switch (h->h0) { case 0: case 1: return n * 2; case 2: return n * 2; case 3: return n * 4; } } return 0; }']],
 'func_088F8C98': [T + X + v for v in [
   'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; for (i = 0; i < t->n8; i++) { E* q = &t->f4[i]; if (q->f20 == id) { e = q; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }',
   'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; int n = t->n8; for (i = 0; i < n; i++) { E* q = &t->f4[i]; if (q->f20 == id) { e = q; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }',
   'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; int n = t->n8; for (i = 0; i < n; i++) { if (t->f4[i].f20 == id) { e = &t->f4[i]; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }',
   'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; int i; if (t) { for (i = 0; i < t->n8; i++) { if (t->f4[i].f20 == id) { e = t->f4 + i; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }',
   'static inline E* Find(T* t, int id){ int i; if (t) { for (i = 0; i < t->n8; i++) { if (t->f4[i].f20 == id) return &t->f4[i]; } } return 0; }\n' + X + 'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = Find(t, id); x->f14C = f; func_088FB5A0(x, e); return 1; }',
   'static inline E* Find(T* t, int id){ int i; if (!t) return 0; for (i = 0; i < t->n8; i++) { E* q = &t->f4[i]; if (q->f20 == id) return q; } return 0; }\n' + X + 'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = Find(t, id); x->f14C = f; func_088FB5A0(x, e); return 1; }']],
}
