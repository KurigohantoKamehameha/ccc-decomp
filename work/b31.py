X = 'extern "C" '
H = 'struct H { unsigned short h0, h2; int a, b; void* fC; };\n' + X + 'int func_08908C34(H*);\n' + X + 'void* memcpy(void*, const void*, unsigned int);\n'
R = 'struct Key { float t; int a, b; };\nstruct Tr { int w[8]; int n; int p; Key* keys; int p2; };\nstruct K { int a, b; float f8; int c, d; Tr* f14; };\nstruct R { K* f0; };\n'
def cp(f, t, n):
    cond = '!= 0' if t == 0 else '!= %d' % t
    return [H + X + 'int %s(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) %s) return 0; memcpy(dst, h->fC, 0x%X); return 1; }' % (f, cond, n),
            H + X + 'int %s(H* h, void* dst){ if (dst && func_08908C34(h) == %d) { memcpy(dst, h->fC, 0x%X); return 1; } return 0; }' % (f, t, n)]
def ms(f, n): return [X + 'void* func_0898D2BC(void*, int, unsigned int);\n' + X + 'void* %s(void* p){ func_0898D2BC(p, -1, 0x%X); return p; }' % (f, n)]
def dd(f): return [X + 'void func_088E1B34(void*);\n' + X + 'void %s(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }' % f]
CANDS = {
 'func_08908D5C': cp('func_08908D5C', 0, 0x20), 'func_08908DC8': cp('func_08908DC8', 1, 0x40),
 'func_08908E38': cp('func_08908E38', 2, 0x200), 'func_08908EA8': cp('func_08908EA8', 3, 0x400),
 'func_08908F18': [H + X + 'int func_08908DC8(H*, void*);\n' + X + 'int func_08908F18(void* x, H* h){ if (!h) return 0; if (func_08908C34(h) != 1) return 0; return func_08908DC8(h, x); }',
                   H + X + 'int func_08908DC8(H*, void*);\n' + X + 'int func_08908F18(void* x, H* h){ if (h && func_08908C34(h) == 1) return func_08908DC8(h, x); return 0; }'],
 'func_089090A0': ms('func_089090A0', 0x20), 'func_089090FC': ms('func_089090FC', 0x40), 'func_08909158': ms('func_08909158', 0x200), 'func_089091B4': ms('func_089091B4', 0x400),
 'func_089090D0': dd('func_089090D0'), 'func_0890912C': dd('func_0890912C'), 'func_08909188': dd('func_08909188'), 'func_089091E4': dd('func_089091E4'), 'func_08909234': dd('func_08909234'),
 'func_08909210': ['struct F { int f0, f4; };\n' + X + 'F* func_08909210(F* f){ f->f0 = 0; f->f4 = -1; return f; }'],
 'func_08909224': ['struct F { int f0, f4; };\n' + X + 'F* func_08909224(F* f){ f->f0 = 0; f->f4 = 0; return f; }'],
 'func_0890A708': ['struct F { int f0, f4, f8; };\n' + X + 'F* func_0890A708(F* f){ f->f0 = 0; f->f4 = -1; f->f8 = 0; return f; }'],
 'func_0890A720': [X + 'void func_0890A778(void*);\n' + X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n' + X + 'void func_0890A720(void* r, int flag){ if (r) { func_0890A778(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }'],
 'func_0890A778': [R + X + 'void func_0890C958(void*);\n' + X + 'void func_0890A778(R* r){ if (r->f0) { func_0890C958(r->f0); r->f0 = 0; } }'],
 'func_0890A7B0': [R + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_0890AB0C(R*);\n' + X + 'void func_0890A7B0(R* r, void* src){ r->f0 = func_0890C820(src, 0, 0, -1, 0, 0); func_0890AB0C(r); }'],
 'func_0890A7F8': [R + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_0890AB0C(R*);\n' + X + 'void func_0890A7F8(R* r, void* src){ r->f0 = func_0890C820(src, 4, 0, -1, 0, 0); func_0890AB0C(r); }'],
 'func_0890A840': [R + X + 'void func_0890AB0C(R*);\n' + X + 'int func_0890A840(R* r, K* k){ if (!k) return 0; r->f0 = k; func_0890AB0C(r); return 1; }'],
 'func_0890A884': [R + X + 'float func_0890A884(R* r){ if (!r->f0) return 0.0f; return r->f0->f8 - 1.0f; }', R + X + 'float func_0890A884(R* r){ if (r->f0) return r->f0->f8 - 1.0f; return 0.0f; }'],
 'func_0890A8A8': [R + X + v for v in [
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; if (tr) { int j; Key* k = &tr->keys[tr->n]; for (j = tr->n - 1, k--; j >= 0; j--, k--) { if (k->t <= t) { *out = k; return; } } } }',
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; int j; Key* k; if (!tr) return; k = tr->keys + tr->n; for (j = tr->n - 1; j >= 0; j--) { k--; if (k->t <= t) { *out = k; return; } } }',
   'void func_0890A8A8(R* r, int i, float t, Key** out){ Tr* tr = &r->f0->f14[i]; int j; if (!tr) return; for (j = tr->n - 1; j >= 0; j--) { if (tr->keys[j].t <= t) { *out = &tr->keys[j]; return; } } }']],
}
