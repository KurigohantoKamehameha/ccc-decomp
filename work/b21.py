X = 'extern "C" '
E16 = 'struct E16 { int id; int a; int f8; int c; };\n' + X + 'int D_08B69BC0[0x400];\n' + X + 'E16 D_08B6ABC0[128];\n'
OBJ = 'struct H { unsigned short h0, h2; };\nstruct R { int pad[3]; H* fC; };\nstruct O { unsigned int f0; int pad[4]; R* f14; };\n'
M = ('struct E32 { int w[8]; };\nstruct E48 { int w[12]; };\nstruct E96 { int w[24]; };\n'
     'struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; int f1C; };\n')
MN = 'static inline int Min(int a, int b){ if (a < b) return a; return b; }\n'
V = 'struct Vec4 { float x, y, z; int w; };\nstruct Ring { Vec4 buf[32]; int idx; int pad[3]; int count; };\n'
CANDS = {
 'func_088F030C': ['struct C { char pad[0x44]; void* vt; };\n' + X + 'void* func_088E1994(unsigned int);\n' + X + 'void func_0890EF1C(C*, int);\n' + X + 'void func_0890F250(void*, C*);\n' + X + 'void func_0890F160(C*, int);\n'
                   + X + 'char D_08A2D4B0[];\n' + X + 'void* D_08A29A48;\n' + X + 'C* D_08A29830;\n'
                   + X + 'void func_088F030C(void){ C* r = 0; C* p = (C*)func_088E1994(0x48); if (p) { func_0890EF1C(p, 0); p->vt = D_08A2D4B0; func_0890F250(D_08A29A48, p); func_0890F160(p, 4); r = p; } D_08A29830 = r; }'],
 'func_088F03DC': [E16 + X + 'E16* func_088F03DC(int id){ int k; if (id == -1 || id < 0 || id >= 0x400) return 0; k = D_08B69BC0[id]; if (k == -1) { int i; E16* e; for (i = 0, e = D_08B6ABC0; i < 128; i++, e++) { if (e->id == id) return e; } return 0; } return &D_08B6ABC0[k]; }',
                   E16 + X + 'E16* func_088F03DC(int id){ int k; if (id == -1 || id < 0 || id >= 0x400) return 0; k = D_08B69BC0[id]; if (k != -1) return &D_08B6ABC0[k]; { int i; E16* e; for (i = 0, e = D_08B6ABC0; i < 128; i++, e++) { if (e->id == id) return e; } } return 0; }'],
 'func_088F0454': [E16 + X + 'E16* func_088F0454(int* out){ int i; E16* e; for (i = 0, e = D_08B6ABC0; i < 128; i++, e++) { if (e->id == -1 && e->f8 == 0) break; } if (i == 128) return 0; if (out) *out = i; return e; }'],
 'func_088F1018': [OBJ + X + 'int func_088F1018(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2 / 16; if (h->h0 == 3) n *= 2; if (n > 32) n = 32; return n; }',
                   OBJ + MN + X + 'int func_088F1018(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2 / 16; if (h->h0 == 3) n *= 2; return Min(n, 32); }',
                   OBJ + X + 'int func_088F1018(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2 / 16; if (h->h0 == 3) n = n * 2; return n > 32 ? 32 : n; }'],
 'func_088F107C': [OBJ + X + 'int func_088F107C(O* o){ H* h; if (!(o->f0 & 4)) return 0; h = o->f14->fC; switch (h->h0) { case 0: case 1: return h->h2 * 2; case 2: return h->h2 * 2; case 3: return h->h2 * 4; } return 0; }',
                   OBJ + X + 'int func_088F107C(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2; switch (h->h0) { case 0: case 1: return n * 2; case 2: return n * 2; case 3: return n * 4; } return 0; }',
                   OBJ + X + 'int func_088F107C(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2; switch (h->h0) { case 0: return n * 2; case 1: return n * 2; case 2: return n * 2; case 3: return n * 4; default: return 0; } }'],
 'func_088F2970': ['struct In { void* r; };\nstruct O { In* f0; void* f4; };\n' + X + 'void func_088E1B68(void*);\n' + X + 'void func_0890C958(void*);\n' + X + 'void func_088E1B34(void*);\n'
                   + X + 'void func_088F2970(O* o){ if (o) { if (o->f4) func_088E1B68(o->f4); if (o->f0) { func_0890C958(o->f0->r); func_088E1B34(o->f0); } func_088E1B34(o); } }'],
 'func_088F59A8': [M + X + 'Mdl* func_0890C820(void*, int, int, int, int, int);\n' + X + 'Mdl* func_088F59A8(void* src){ Mdl* m = func_0890C820(src, 0, 0, -1, 0, 0); if (!m) return 0; m->e10 = (E32*)(m + 1); m->e14 = (E48*)(m->e10 + m->n4); m->e18 = (E96*)(m->e14 + m->n8); return m; }'],
 'func_088F8344': ['struct O { int a, b; void* f8; };\n' + X + 'void func_088E1B68(void*);\n' + X + 'void func_088E1B34(void*);\n' + X + 'void func_088F8344(O* o){ if (o) { if (o->f8) func_088E1B68(o->f8); func_088E1B34(o); } }'],
 'func_088F8384': ['struct O { int a, b; int* f8; };\n' + X + 'void func_088F8384(O* o, int i, int v){ o->f8[i] = v; }'],
 'func_088F8398': ['struct O { int a, b, c; int fC; };\n' + X + 'void func_088F8398(O* o, int v){ o->fC = v; }'],
 'func_088F83A0': ['struct O { int a, b, c; int fC; };\n' + X + 'O* func_088F83A0(O* o){ if (o) o->fC++; return o; }'],
 'func_088F8C7C': ['struct O { int a, b, c; int fC; };\n' + X + 'O* func_088F8C7C(O* o){ if (o) o->fC++; return o; }'],
 'func_088F85C0': [X + 'int func_088F83BC(int, int, int, int, int, int);\n' + X + 'int func_088F85C0(int a, int b, int c, int d, int e){ return func_088F83BC(a, a, b, c, d, e); }'],
 'func_088F8850': [X + 'int func_088F85EC(int, int, int, int, int, int, int);\n' + X + 'int func_088F8850(int a, int b, int c, int d, int e, int f){ return func_088F85EC(a, a, b, c, d, e, f); }'],
 'func_088F8880': ['struct O { unsigned int f0; int pad[3]; void* f10; };\n' + X + 'void func_088FB8F8(void*);\n' + X + 'void func_088FF220(void*);\n' + X + 'int func_088FD444(void*);\n'
                   + X + 'void func_088F8880(O* o, int on){ if (on) func_088FB8F8(o->f10); else func_088FF220(o->f10); if (func_088FD444(o->f10)) o->f0 |= 2; }'],
 'func_088F8C98': ['struct E { int w[8]; int f20; };\nstruct T { int a; E* f4; int n8; };\nstruct Xo { char pad[0x14C]; float f14C; };\n' + X + 'void func_088FB5A0(Xo*, E*);\n'
                   + X + 'int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; for (i = 0; i < t->n8; i++) { if (t->f4[i].f20 == id) { e = &t->f4[i]; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }'],
 'func_088F8DE0': [V + X + 'void func_088F8DE0(Ring* r, const Vec4* v){ r->buf[r->idx] = *v; r->idx++; r->idx &= 0x1F; r->count++; if (r->count > 32) r->count = 32; }',
                   V + MN + X + 'void func_088F8DE0(Ring* r, const Vec4* v){ r->buf[r->idx] = *v; r->idx++; r->idx &= 0x1F; r->count++; r->count = Min(r->count, 32); }',
                   V + X + 'void func_088F8DE0(Ring* r, const Vec4* v){ r->buf[r->idx] = *v; r->idx++; r->idx &= 0x1F; r->count++; r->count = r->count > 32 ? 32 : r->count; }',
                   V + X + 'void func_088F8DE0(Ring* r, const Vec4* v){ r->buf[r->idx] = *v; r->idx = r->idx + 1; r->idx = r->idx & 0x1F; r->count = r->count + 1; r->count = (r->count < 33) ? r->count : 32; }'],
}
