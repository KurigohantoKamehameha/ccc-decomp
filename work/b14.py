X = 'extern "C" '
G = ('struct S4 { int v; };\nstruct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };\n'
     'struct Grp { char pad[0x84]; int n; El* e; };\n')
T = 'struct Ent { void* p0; int id; int f8; void* fC; };\n' + X + 'Ent D_08B68AD8[256];\n'
H = 'struct P { int a; char* b; };\nstruct H { short flags; short pad; int n4; int f8; P* fC; };\n'
CANDS = {
 'func_088E4F40': [G+X+'int func_088E4F40(Grp* g, int idx, int k){ if (g && g->e && idx >= 0 && k >= 0) { El* e = &g->e[idx]; if (e->flags & 1) { int n = k * 3 + 2; return e->f1C[n]; } return -1; } return -1; }',
                   G+X+'int func_088E4F40(Grp* g, int idx, int k){ El* e; int n; if (!g || !g->e || idx < 0 || k < 0) return -1; e = &g->e[idx]; if (!(e->flags & 1)) return -1; n = k * 3 + 2; return e->f1C[n]; }'],
 'func_088E523C': [G+X+'S4 func_088E523C(Grp* g, int idx){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; return e->f184; } S4 r; r.v = -1; return r; }',
                   G+X+'S4 func_088E523C(Grp* g, int idx){ S4 r; if (!g || !g->e || idx < 0 || idx >= g->n) { r.v = -1; return r; } return g->e[idx].f184; }'],
 'func_088E529C': [G+X+'void func_088E529C(Grp* g, int idx, S4 v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; e->f184 = v; } }'],
 'func_088E52EC': [G+X+'void func_088E52EC(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; e->f94 = v[0]; e->fB0 = v[1]; } }'],
 'func_088E5434': [H+X+'char* func_088E5434(H* h, int n){ int s = 0; int i; char* b; for (i = 0; i < n; i++) s += h->fC[i].a; b = (char*)h + h->n4 * 8 + 0x10; if (h->flags & 2) return b + s * 0x34; return b + s * 0x28; }',
                   H+X+'char* func_088E5434(H* h, int n){ int i; int s = 0; short fl = h->flags; char* b = (char*)(h + 1) + h->n4 * 8; for (i = 0; i < n; i++) s += h->fC[i].a; if (fl & 2) return b + s * 0x34; return b + s * 0x28; }',
                   H+X+'char* func_088E5434(H* h, int n){ int i; int n4 = h->n4; int s = 0; short fl = h->flags; for (i = 0; i < n; i++) s += h->fC[i].a; if (fl & 2) return (char*)h + n4 * 8 + 0x10 + s * 0x34; return (char*)h + n4 * 8 + 0x10 + s * 0x28; }'],
 'func_088E5674': [T+X+'void* func_088E54A8(void*, Ent*, int);\n'+X+'void* func_088E5674(void* a, int id){ int i; Ent* e; for (i = 0, e = D_08B68AD8; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return func_088E54A8(a, e, id); }'],
 'func_088E56F0': [T+X+'void func_088E1B68(void*);\n'+X+'void func_0890C958(void*);\n'+X+'void func_088E56F0(int i){ Ent* e = &D_08B68AD8[i]; if (e->fC) { func_088E1B68(e->fC); if (e->p0) func_0890C958(e->p0); e->fC = 0; e->id = -1; e->f8 = 0; } }'],
 'func_088E5754': [T+X+'void func_088E56F0(int);\n'+X+'void func_088E5754(int id){ int i; Ent* e; for (i = 0, e = D_08B68AD8; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) func_088E56F0(i); }'],
 'func_088E57B0': [T+X+'Ent* func_088E57B0(int id){ Ent* e = D_08B68AD8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }'],
 'func_088E5800': [T+X+'double* func_088E5800(int id, int k){ Ent* e = D_08B68AD8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return (double*)e->fC + k; }',
                   'struct Q { int a, b; };\nstruct Ent { void* p0; int id; int f8; Q* fC; };\n'+X+'Ent D_08B68AD8[256];\n'+X+'Q* func_088E5800(int id, int k){ Ent* e = D_08B68AD8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return &e->fC[k]; }'],
 'func_088E59CC': ['struct O { int flags; int f4; void* f8; int pad[4]; void* f1C; };\n'+X+'void func_088E1B68(void*);\n'+X+'void func_088E1B34(void*);\n'+X+'void func_088E59CC(O* o){ if (o) { if (o->f1C) func_088E1B68(o->f1C); if (!(o->flags & 0x10) && o->f8) func_088E1B68(o->f8); func_088E1B34(o); } }'],
 'func_088E5A30': ['struct S34 { int x; char pad[0x30]; };\nstruct S28 { int x; char pad[0x24]; };\nstruct P { int a; char* b; };\nstruct H { short flags; short pad; int n4; int f8; P* fC; };\nstruct O { char pad[0x30]; int f30; };\n'
                   +X+'int func_088E5A30(O* o, H* h, int k){ P* p = &h->fC[k]; if (h->flags & 2) return ((S34*)p->b)[p->a - 1].x + o->f30; return ((S28*)p->b)[p->a - 1].x + o->f30; }',
                   'struct S34 { int x; char pad[0x30]; };\nstruct S28 { int x; char pad[0x24]; };\nstruct P { int a; char* b; };\nstruct H { short flags; short pad; int n4; int f8; P* fC; };\nstruct O { char pad[0x30]; int f30; };\n'
                   +X+'int func_088E5A30(O* o, H* h, int k){ short fl = h->flags; P* p = &h->fC[k]; char* b = p->b; int a = p->a; int base = o->f30; if (fl & 2) return ((S34*)b)[a - 1].x + base; return ((S28*)b)[a - 1].x + base; }'],
}
