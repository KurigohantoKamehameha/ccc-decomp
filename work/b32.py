import runpy
B = runpy.run_path('work/b31.py'); H = B['H']; X = B['X']; R = B['R']
CANDS = {
 'func_08908DC8': [H + X + v for v in [
   'int func_08908DC8(H* h, void* dst){ int t; if (!dst) return 0; t = func_08908C34(h); if (t != 1) return 0; memcpy(dst, h->fC, 0x40); return 1; }',
   'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) - 1) return 0; memcpy(dst, h->fC, 0x40); return 1; }',
   'int func_08908DC8(H* h, void* dst){ if (dst == 0) return 0; if (func_08908C34(h) != 1) return 0; memcpy(dst, h->fC, 64); return 1; }',
   'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; if (1 != func_08908C34(h)) return 0; memcpy(dst, h->fC, 0x40); return 1; }']],
 'func_0890A8A8': [R + X + v for v in [
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = r->f0->f14 + i; int j; Key* k; if (!tr) return; k = &tr->keys[tr->n - 1]; for (j = tr->n - 1; j >= 0; j--, k--) { if (k->t <= t) { *out = k; return; } } }',
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; int n; Key* k; int j; if (!tr) return; n = tr->n; k = &tr->keys[n]; for (j = n - 1; j >= 0; j--) { k--; if (k->t <= t) { *out = k; return; } } }',
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; int n; Key* k; int j; if (!tr) return; n = tr->n; k = tr->keys + n - 1; for (j = n - 1; j >= 0; j--, k--) { if (k->t <= t) { *out = k; return; } } }',
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; int n; Key* k; int j; if (tr) { n = tr->n; k = tr->keys + n; for (j = n - 1, k = k - 1; j >= 0; j--, k--) { if (k->t <= t) { *out = k; break; } } } }']],
}
