X = 'extern "C" '
F = 'struct F { int a, b; unsigned int f8; };\n'
C = 'struct K { float f0; float f4; };\nstruct C { char pad[0x18]; void* vt; K* f1C; };\n'
G = ('struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };\n'
     + X + 'G* func_0890B188(void);\n')
CANDS = {
 'func_0890AAD8': [F + X + 'void func_0890AAD8(F* f, unsigned int m){ f->f8 |= m; }'],
 'func_0890AAE8': [F + X + 'void func_0890AAE8(F* f, unsigned int m){ f->f8 &= ~m; }'],
 'func_0890AAFC': [F + X + 'int func_0890AAFC(F* f, unsigned int m){ return (f->f8 & m) != 0; }', F + X + 'bool func_0890AAFC(F* f, unsigned int m){ return (f->f8 & m) != 0; }'],
 'func_0890AC1C': [C + X + 'void func_0890E63C(C*);\n' + X + 'C* func_0890AC1C(C* c){ func_0890E63C(c); c->f1C = 0; return c; }'],
 'func_0890AC48': [C + X + 'char D_08A2D050[];\n' + X + 'void func_0890ACB8(C*);\n' + X + 'void func_0890E674(C*, int);\n' + X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n'
                   + X + 'void func_0890AC48(C* c, int flag){ if (c) { c->vt = D_08A2D050; func_0890ACB8(c); func_0890E674(c, 0); if (flag & 1) func_0890E7CC(func_088E1918(3), c); } }'],
 'func_0890ACB8': [C + X + 'void func_0890C958(void*);\n' + X + 'void func_0890ACB8(C* c){ if (c->f1C) { func_0890C958(c->f1C); c->f1C = 0; } }'],
 'func_0890ACF0': [C + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_0890B068(C*);\n' + X + 'void func_0890ACF0(C* c, void* src){ c->f1C = func_0890C820(src, 0, 0, -1, 0, 0); func_0890B068(c); }'],
 'func_0890AD38': [C + X + 'K* func_0890C820(void*, int, int, int, int, int);\n' + X + 'void func_0890B068(C*);\n' + X + 'void func_0890AD38(C* c, void* src){ c->f1C = func_0890C820(src, 4, 0, -1, 0, 0); func_0890B068(c); }'],
 'func_0890AD80': [C + X + 'float func_0890AD80(C* c){ K* k = c->f1C; if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }'],
 'func_0890B0F4': [G + X + 'void func_0890B0F4(void){ switch (func_0890B188()->f24) { case 1: break; case 2: break; case 3: break; case 4: break; } }',
                   G + X + 'void func_0890B0F4(void){ G* g = func_0890B188(); switch (g->f24) { case 0: break; case 1: break; case 2: break; case 3: break; case 4: break; } }'],
 'func_0890B144': [X + 'int sceIoIoctl(int, unsigned int, void*, int, void*, int);\n' + X + 'char D_089BE5B0[];\n' + X + 'int func_0890B144(int fd){ if (sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0)) return -1; return 0; }',
                   X + 'int sceIoIoctl(int, unsigned int, void*, int, void*, int);\n' + X + 'char D_089BE5B0[];\n' + X + 'int func_0890B144(int fd){ int r = 0; if (sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0) != 0) r = -1; return r; }'],
 'func_0890B188': [G + X + 'G D_08A299D0;\n' + X + 'G* func_0890B188(void){ return &D_08A299D0; }'],
 'func_0890B2F0': [G + X + 'int func_0890B2F0(void){ if (func_0890B188()->f18) return 1; return 0; }', G + X + 'int func_0890B2F0(void){ return func_0890B188()->f18 != 0; }'],
 'func_0890B31C': [X + 'void func_0890B980(void);\n' + X + 'int func_0890B2F0(void);\n' + X + 'void func_0896E640(void);\n' + X + 'int sceKernelDelayThread(unsigned int);\n' + X + 'int sceKernelCheckCallback(void);\n'
                   + X + 'void func_0890B31C(void){ for (;;) { func_0890B980(); if (!func_0890B2F0()) break; func_0896E640(); sceKernelDelayThread(1000); sceKernelCheckCallback(); } }'],
 'func_0890B368': [G + X + 'int func_08972DA0(int, int, int);\n' + X + 'int func_0890B368(int a, int b){ int r = 0; if (func_08972DA0(func_0890B188()->f0, a, b)) r = 1; return r; }'],
 'func_0890B490': [X + 'int sceUmdGetDriveStat(void);\n' + X + 'int func_0890B490(void){ int st = sceUmdGetDriveStat(); if ((st & 0x20) && !(st & 5)) return 1; return 0; }'],
 'func_0890B6E8': [G + X + 'void* D_08A29B10;\n' + X + 'int func_08914714(void*);\n' + X + 'void* func_088E11BC(void);\n' + X + 'int func_088E12E4(void*);\n'
                   + X + 'int func_0890B6E8(void){ if (!func_0890B188()->b29) { if (D_08A29B10) return func_08914714(D_08A29B10); } else { void* v = func_088E11BC(); if (v) return func_088E12E4(v); } return 0; }'],
 'func_0890B758': [X + 'void func_0890B8F0(unsigned char);\n' + X + 'void func_0890B758(unsigned char x){ func_0890B8F0(x); }'],
 'func_0890B774': [G + X + 'int func_0890B5BC(int, int);\n' + X + 'void func_0890B0F4(void);\n' + X + 'void func_0890B8F0(unsigned char);\n'
                   + X + 'void func_0890B774(void){ G* g = func_0890B188(); if (g->f24 && !g->b28) { if (func_0890B5BC(g->f24, 1)) { func_0890B0F4(); func_0890B8F0(0); g->b28 = 1; } } }'],
 'func_0890B7DC': [G + X + 'int criFsBinder_Unbind(int);\n' + X + 'int func_0890B7DC(void){ G* g = func_0890B188(); int r = 0; if (g->fC) { r = criFsBinder_Unbind(g->fC); if (!r) { g->fC = 0; g->f14 = 0; g->b20 = 0; } } return r; }'],
 'func_0890B82C': [G + X + 'char D_089BE5C0[];\n' + X + 'int func_08970620(int, int, const char*, int, int, int*);\n' + X + 'int func_0890B82C(void){ G* g = func_0890B188(); if (g->f14 == 1) return -1; return func_08970620(g->f0, 0, D_089BE5C0, g->f4, g->f8, &g->fC); }'],
 'func_0890B880': [G + X + 'char D_089BE5C0[];\n' + X + 'char D_089BE63C[];\n' + X + 'int func_08970A00(int, int, const char*, int, const char*, int, int, int*);\n' + X + 'int func_0890B880(void){ G* g = func_0890B188(); if (g->f14 == 2) return -1; return func_08970A00(g->f0, 0, D_089BE63C, 0, D_089BE5C0, g->f4, g->f8, &g->fC); }'],
}
