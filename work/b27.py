X = 'extern "C" '
O = ('struct E60 { int w[11]; int f2C; int w2[3]; };\nstruct Sk { int a[5]; E60* f14; };\nstruct E24 { int a, b, c; void* fC; int d, e; };\n'
     'struct O { int f0; Sk* f4; char p8[0x140 - 8]; E24* f140; char p144[0x154 - 0x144]; float f154; char p158[0x1AC - 0x158]; float f1AC; char p1B0[0x1BC - 0x1B0]; float f1BC; char p1C0[4]; int f1C4; char p1C8[0x21C - 0x1C8]; float f21C; float f220; int f224; };\n')
R = 'struct K { int a, b, c, d, e; float f14; };\nstruct R { K* f0; };\n'
CANDS = {
 'func_088FDE00': [O + X + 'int func_088FBB04(O*, int);\n' + X + 'void func_088FDDBC(O*, int, unsigned char);\n' + X + 'void func_088FDE00(O* o, int id, unsigned char v){ func_088FDDBC(o, func_088FBB04(o, id), v); }'],
 'func_088FDE40': [O + X + 'void func_088FDE40(O* o, int v){ o->f1C4 = v; }'],
 'func_088FDE48': [X + 'int D_08A29930[];\n' + X + 'int func_088FDE48(void* a, int b, int i){ return D_08A29930[i]; }'],
 'func_088FE7C8': [O + X + 'void func_088FE7C8(O* o, float f){ o->f154 = f; }'],
 'func_088FE7D0': [O + X + 'void func_088FE7D0(O* o, float f){ o->f1AC = f; }'],
 'func_088FE7D8': [O + X + 'void func_088FE7D8(O* o, float f){ o->f1BC = f; }'],
 'func_088FE7E0': [O + X + 'E24* func_088FD62C(O*, int);\n' + X + 'int func_08908C34(void*);\n' + X + 'int func_088FE7E0(O* o, int i){ int r = -1; E24* e = func_088FD62C(o, i); if (e) r = func_08908C34(e->fC); return r; }'],
 'func_088FE820': [O + X + 'E24* func_088FD62C(O*, int);\n' + X + 'int func_08908CB8(void*);\n' + X + 'int func_088FE820(O* o, int i){ int r = -1; E24* e = func_088FD62C(o, i); if (e) r = func_08908CB8(e->fC); return r; }'],
 'func_088FE990': [O + X + 'void func_088FE990(O* o, float a, float b, int c){ o->f21C = a; o->f220 = b; o->f224 = c; }'],
 'func_08901268': [O + X + 'int func_088F0FD8(E24*);\n' + X + 'int func_08901268(O* o, int i){ int n = 0; int j = o->f4->f14[i].f2C; if (j != -1) n = func_088F0FD8(&o->f140[j]) + 7; return n + 1; }'],
 'func_089017EC': [O + X + 'int func_088F0FD8(E24*);\n' + X + 'int func_089017EC(O* o, int i){ int j = o->f4->f14[i].f2C; if (j == -1) return 9; return func_088F0FD8(&o->f140[j]) + 14 + 2 + 1; }',
                   O + X + 'int func_088F0FD8(E24*);\n' + X + 'int func_089017EC(O* o, int i){ int n; int j = o->f4->f14[i].f2C; if (j == -1) return 9; n = func_088F0FD8(&o->f140[j]) + 14; n += 2; return n + 1; }'],
 'func_08906654': ['struct V { float x, y, z, w; };\n' + X + 'float sqrtf(float);\n' + X + 'float func_08906654(const V* p, const V* n){ return (n->x * p->x + n->y * p->y + n->z * p->z + n->w) / sqrtf(n->x * n->x + n->y * n->y + n->z * n->z); }',
                   'struct V { float x, y, z, w; };\n' + X + 'float func_08906654(const V* p, const V* n){ return (n->x * p->x + n->y * p->y + n->z * p->z + n->w) / __builtin_sqrtf(n->x * n->x + n->y * n->y + n->z * n->z); }'],
 'func_089066AC': ['struct F { unsigned int f0; };\n' + X + 'int func_089066AC(F* f){ f->f0 |= 0x8000; return 0; }'],
 'func_0890776C': ['struct F { int f0; int f4; };\n' + X + 'F* func_0890776C(F* f){ f->f0 = 0; f->f4 = -1; return f; }'],
 'func_08907780': [X + 'void func_089077D8(void*);\n' + X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n' + X + 'void func_08907780(void* r, int flag){ if (r) { func_089077D8(r); if (flag & 1) func_0890E7CC(func_088E1918(3), r); } }'],
 'func_089077D8': [R + X + 'void func_0890C958(void*);\n' + X + 'void func_089077D8(R* r){ if (r->f0) { func_0890C958(r->f0); r->f0 = 0; } }'],
 'func_08907810': [R + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_08907910(R*);\n' + X + 'void func_08907810(R* r, void* src){ r->f0 = func_0890C820(src, 0, 0, -1, 0, 0); func_08907910(r); }'],
 'func_08907858': [R + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_08907910(R*);\n' + X + 'void func_08907858(R* r, void* src){ r->f0 = func_0890C820(src, 4, 0, -1, 0, 0); func_08907910(r); }'],
 'func_089078A0': [R + X + 'float func_089078A0(R* r){ if (!r->f0) return 0.0f; return r->f0->f14; }', R + X + 'float func_089078A0(R* r){ if (r->f0) return r->f0->f14; return 0.0f; }'],
 'func_089078BC': ['struct E { char p[0x28]; short id; char p2[0x26]; };\nstruct T { int a; int n; int b; E* e; };\nstruct R { T* f0; };\n' + X + 'int func_089078BC(R* r, int id){ T* t; E* e; int n; int i; if (id == -1) return -1; t = r->f0; e = t->e; n = t->n; for (i = 0; i < n; i++, e++) { if (e->id == id) return i; } return -1; }'],
 'func_08908CB8': ['struct H { unsigned short h0; };\n' + X + 'int func_08908CB8(H* h){ if (!h) return -1; switch (h->h0) { case 0: return 1; case 1: return 0; case 2: return 2; case 3: return 3; } return -1; }',
                   'struct H { unsigned short h0; };\n' + X + 'int func_08908CB8(H* h){ int r = -1; if (h) { switch (h->h0) { case 0: r = 1; break; case 1: r = 0; break; case 2: r = 2; break; case 3: r = 3; break; } } return r; }'],
 'func_08908D18': [X + 'int func_08908D18(int t){ switch (t) { case 0: case 1: return 0x10; case 2: return 0x100; case 3: return 0x100; } return 0; }'],
}
