X = 'extern "C" '
K = 'struct K { int f0; float f4, f8, fC, f10; int pad14[2]; float f1C; int pad20[2]; int f28; int f2C; };\n'
KB = K + X + 'void func_088E5C1C(void* self, K* o, const K* a, const K* b, float dur, float t){ float D = dur * (1.0f / 256); float T = t * (1.0f / 256); '
L = 'struct Cmd { int type; Cmd* next; int f8; };\nstruct Lay { int a; Cmd** tails; };\n' + X + 'Lay* D_08B69ADC;\n' + X + 'Lay* D_08B69AD8;\n' + X + 'int func_0898C678(int);\n'
C8 = 'struct Cmd { int type; Cmd* next; int f8; };\n' + X + 'Cmd* func_088E73C4(int);\n' + X + 'int func_088E7448(Cmd*, int, int);\n'
O = 'struct B { int a, b, f8; };\nstruct A { int a; B* f4; };\nstruct O { char pad[0xC]; A* fC; char p2[0x10]; int f20; char p3[0xC]; int f30; };\n'
CANDS = {
 'func_088E5C1C': [KB + 'o->f4 = a->f4 + (b->f4 - a->f4) / D * T; o->f8 = a->f8 + (b->f8 - a->f8) / D * T; o->fC = a->fC + (b->fC - a->fC) / D * T; o->f10 = a->f10 + (b->f10 - a->f10) / D * T; o->f28 = -1; o->f2C = 0; o->f1C = a->f1C + (b->f1C - a->f1C) / D * T; }',
                   KB + 'o->f4 = a->f4 + (b->f4 - a->f4) / D * T; o->f8 = a->f8 + (b->f8 - a->f8) / D * T; o->fC = a->fC + (b->fC - a->fC) / D * T; o->f10 = a->f10 + (b->f10 - a->f10) / D * T; o->f1C = a->f1C + (b->f1C - a->f1C) / D * T; o->f28 = -1; o->f2C = 0; }'],
 'func_088E5DB4': [O + X + 'void func_088E5DB4(O* o, int v){ if (v == -1) { if (o->fC) o->f20 = (o->fC->f4->f8 + o->f30) << 8; } else { int t = v << 8; int m; o->f20 = t; m = (o->fC->f4->f8 + o->f30) << 8; if (m < t) t = m; o->f20 = t; } }',
                   O + X + 'void func_088E5DB4(O* o, int v){ A* a = o->fC; if (v == -1) { if (a) o->f20 = (a->f4->f8 + o->f30) << 8; } else { int m; o->f20 = v << 8; m = (a->f4->f8 + o->f30) << 8; o->f20 = (m < (v << 8)) ? m : (v << 8); } }'],
 'func_088E73C4': [X + 'int D_08A2977C;\n' + X + 'int D_08A29780;\n' + X + 'char* D_08A29770;\n' + X + 'void* func_088E73C4(int size){ int cur; int nc; size = (size + 3) & ~3; cur = D_08A2977C; nc = cur + size; if (nc < D_08A29780) { D_08A2977C = nc; return D_08A29770 + cur; } return 0; }'],
 'func_088E7448': [L + X + 'int func_088E7448(Cmd* c, int layer, int pri){ if (pri < 0) { int i = func_0898C678(pri); D_08B69ADC[layer].tails[i]->next = c; c->next = 0; D_08B69ADC[layer].tails[i] = c; } else { D_08B69AD8[layer].tails[pri]->next = c; c->next = 0; D_08B69AD8[layer].tails[pri] = c; } return 1; }'],
 'func_088E766C': [X + 'int D_08A29788;\n' + X + 'void* D_08A2979C;\n' + X + 'void* func_088F04B8(int);\n' + X + 'void func_088F0CC8(void*, int);\n' + X + 'void* func_088E766C(int id){ void* p; if (id == D_08A29788) return D_08A2979C; p = func_088F04B8(id); if (!p) return 0; func_088F0CC8(p, id); D_08A2979C = p; D_08A29788 = id; return p; }'],
 'func_088E8A48': [C8 + X + 'int func_088E8A48(int v, int layer, int pri){ Cmd* c = func_088E73C4(0xC); if (!c) return 0; func_088E7448(c, layer, pri); c->type = 0xD; c->f8 = v; return 1; }'],
 'func_088E8AFC': [C8 + X + 'int func_088E8AFC(int v, int layer, int pri){ Cmd* c = func_088E73C4(0xC); if (!c) return 0; func_088E7448(c, layer, pri); c->type = 0xE; c->f8 = v; return 1; }'],
 'func_088E74FC': [X + 'float func_08999448(float);\n' + X + 'float func_08999470(float);\n' + X + 'void func_088E74FC(float* x, float* y, float t){ float c = func_08999448(t); float s = func_08999470(t); float nx = *x * c - *y * s; float ny = *x * s + *y * c; *x = nx; *y = ny; }'],
}
