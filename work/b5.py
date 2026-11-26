L = 'struct L { int n; L* prev; L* next; };\n'
G = 'struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };\nstruct G { char pad[0x84]; int count; E* items; };\n'
CANDS = {
 'func_088E41B8': [L+'extern "C" void func_088E41B8(L* l, L* node){ node->prev = l; node->next = l->next; l->next->prev = node; l->next = node; }'],
 'func_088E41D0': [L+'extern "C" void func_088E41D0(L* n){ n->prev->next = n->next; n->next->prev = n->prev; n->next = 0; n->prev = 0; }'],
 'func_088E41F0': [L+'extern "C" int func_088E41F0(L* l){ int n = 0; L* p; for (p = l->prev; p != l; p = p->prev) n++; return n; }',
                   L+'extern "C" int func_088E41F0(L* l){ int n = 0; L* p = l->prev; while (p != l) { p = p->prev; n++; } return n; }'],
 'func_088E4398': ['struct S { int id; int a, b, c, d, e; };\nextern "C" S D_08B672D8[256];\nextern "C" int func_088E4398(void){ int i; S* s = D_08B672D8; for (i = 0; i < 256; i++, s++) { s->id = -1; s->a = 0; s->b = 0; s->c = 0; s->d = 0; s->e = 0; } return 1; }',
                   'struct S { int id; int a, b, c, d, e; };\nextern "C" S D_08B672D8[256];\nextern "C" int func_088E4398(void){ int i; for (i = 0; i < 256; i++) { D_08B672D8[i].id = -1; D_08B672D8[i].a = 0; D_08B672D8[i].b = 0; D_08B672D8[i].c = 0; D_08B672D8[i].d = 0; D_08B672D8[i].e = 0; } return 1; }'],
 'func_088E4AC0': ['extern "C" int func_088E49F4(void*, int, int);\nextern "C" int func_088E4AC0(void* p){ return func_088E49F4(p, -1, 0); }'],
 'func_088E4C00': [G+'extern "C" void func_088E4C00(G* g, int v){ int i; for (i = 0; i < g->count; i++) g->items[i].f10 = v; }'],
 'func_088E4CD4': [G+'extern "C" void func_088E4CD4(G* g, int i, int v){ if (g && g->items && i >= 0) g->items[i].f10 = v; }'],
 'func_088E4D08': [G+'extern "C" int func_088E4D08(G* g, int i){ if (g && g->items && i >= 0) return g->items[i].f10; return -1; }'],
 'func_088E4D40': [G+'extern "C" int func_088E4D40(G* g){ if (g) return g->count; return 0; }'],
 'func_088E4D58': [G+'extern "C" void func_088E4D58(G* g, int i, float* out){ E* e = &g->items[i]; out[0] = e->v[0]; out[1] = e->v[1]; out[2] = e->v[2]; }'],
 'func_088E4FAC': [G+'extern "C" int func_088E4FAC(G* g, int i, int** out){ if (g && g->items && i >= 0) { *out = &g->items[i].f1A0; return 1; } return 0; }'],
 'func_088E540C': ['struct T { int a, b, c, d, e; int* tab; };\nextern "C" void func_088E540C(T* t, int i, int v){ if (t->tab) t->tab[i] = v; }'],
 'func_088E5428': ['extern "C" char* func_088E5428(char* p){ return p + 16; }', 'struct H { int a[4]; int b; };\nextern "C" int* func_088E5428(H* h){ return &h->b; }'],
 'func_088E5D8C': ['struct K { int a; void* h; char pad[0x38]; int x[16]; int y[16]; };\nextern "C" void func_088E48E4(void*, int, int*, int*);\nextern "C" void func_088E5D8C(K* k){ func_088E48E4(k->h, 0, k->x, k->y); }'],
 'func_088E5E20': ['struct B { int a, b, f8; }; struct A { int a; B* b; }; struct M { int a, b, c; A* fC; char pad[0x30 - 0x10]; int f30; };\nextern "C" int func_088E5E20(M* m){ if (m->fC) return m->fC->b->f8 + m->f30; return 0; }'],
 'func_088E5E48': ['extern "C" int func_088E5E48(int* p){ if (p) return *p; return 0; }'],
}
