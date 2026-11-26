X = 'extern "C" '
G = ('struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };\n'
     'struct Grp { char pad[0x84]; int n; El* e; };\n')
T = 'struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };\n' + X + 'Ent D_08B672D8[256];\n'
CANDS = {
 'func_088E4284': [X+'unsigned int strlen(const char*);\n'+X+'char* strcpy(char*, const char*);\n'+X+'char* func_088E4284(const char* p, char* d){ int n = strlen(p); int i; strcpy(d, p); for (i = n - 1; i >= 0; i--) { char c = p[i]; if (c == 0x5C || c == 0x2F) { d[i] = 0; break; } } return d; }'],
 'func_088E430C': [X+'unsigned int strlen(const char*);\n'+X+'char* strcpy(char*, const char*);\n'+X+'char* func_088E430C(const char* p, char* d){ int found = 0; int i; for (i = strlen(p) - 1; i > 0; i--) { char c = p[i]; if (c == 0x5C || c == 0x2F) { found = 1; break; } } if (found) i++; strcpy(d, p + i); return d; }',
                   X+'unsigned int strlen(const char*);\n'+X+'char* strcpy(char*, const char*);\n'+X+'char* func_088E430C(const char* p, char* d){ int found = 0; int n = strlen(p); int i; for (i = n - 1; i > 0; i--) { char c = p[i]; if (c == 0x5C || c == 0x2F) { found = 1; break; } } if (found) i++; strcpy(d, p + i); return d; }'],
 'func_088E45B0': [T+X+'void* func_088E43D8(void*, Ent*, int, void*);\n'+X+'void* func_088E45B0(void* a, int id, void* b){ Ent* e = D_08B672D8; int i; for (i = 0; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return func_088E43D8(a, e, id, b); }'],
 'func_088E46E4': [T+X+'void func_088E4630(int);\n'+X+'void func_088E46E4(int id){ Ent* e = D_08B672D8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) func_088E4630(i); }'],
 'func_088E4740': [T+X+'Ent* func_088E4740(int id){ Ent* e = D_08B672D8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }'],
 'func_088E4AE0': [G+X+'void func_088E4AE0(Grp* g, int v){ int i; for (i = 0; i < g->n; i++) { if (g->e[i].flags & 1) g->e[i].f4 = v << 16; } }'],
 'func_088E4B2C': [G+X+'void func_088E4B2C(Grp* g, int idx, int v){ if (g && g->e && idx >= 0 && idx < g->n) g->e[idx].f4 = v << 16; }'],
 'func_088E4B74': [G+X+'void func_088E4B74(Grp* g, int m){ int i; for (i = 0; i < g->n; i++) g->e[i].flags |= m; }'],
 'func_088E4BB8': [G+X+'void func_088E4BB8(Grp* g, int m){ int i; for (i = 0; i < g->n; i++) g->e[i].flags &= ~m; }'],
 'func_088E4C3C': [G+X+'void func_088E4C3C(Grp* g){ int i; for (i = 0; i < g->n; i++) { g->e[i].f10++; g->e[i].f10 = -g->e[i].f10; } }'],
 'func_088E4C88': [G+X+'void func_088E4C88(Grp* g){ int i; for (i = 0; i < g->n; i++) { g->e[i].f10 = -g->e[i].f10; g->e[i].f10--; } }'],
 'func_088E4D88': [G+X+'void func_088E4D88(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0 && v) { El* e = &g->e[idx]; e->f1D0[0] = v[0]; e->f1D0[1] = v[1]; e->f1D0[2] = v[2]; } }',
                   G+X+'void func_088E4D88(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0 && v) { g->e[idx].f1D0[0] = v[0]; g->e[idx].f1D0[1] = v[1]; g->e[idx].f1D0[2] = v[2]; } }'],
 'func_088E4DD8': [G+X+'void func_088E4DD8(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0) { El* e = &g->e[idx]; e->f44 = v[0]; e->f64 = v[1]; e->flags |= 0x2000; } }',
                   G+X+'void func_088E4DD8(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0) { g->e[idx].f44 = v[0]; g->e[idx].f64 = v[1]; g->e[idx].flags |= 0x2000; } }'],
 'func_088E4ED8': [G+X+'void func_088E4ED8(Grp* g, int idx, int k, int v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; if (e->flags & 1) e->f1C[k * 3 + 2] = v; } }',
                   G+X+'void func_088E4ED8(Grp* g, int idx, int k, int v){ if (g && g->e && idx >= 0 && idx < g->n && (g->e[idx].flags & 1)) g->e[idx].f1C[k * 3 + 2] = v; }'],
}
