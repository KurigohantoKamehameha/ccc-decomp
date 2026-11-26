import runpy
X = 'extern "C" '
G = runpy.run_path('work/b35.py')['G'].replace(X + 'G* func_0890B188(void);\n', '') + X + 'G D_08A299D0;\n'
FL = ('struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };\n')
CANDS = {
 'func_0890BB08': [G + X + 'void func_0890BB08(void){ G* g = &D_08A299D0; g->f0 = 0; g->f4 = 0; g->f8 = 0; g->fC = 0; g->f10 = 0; g->f14 = 0; g->f18 = 0; g->f1C = 0; g->b20 = 0; g->f24 = 0; g->b28 = 0; g->b29 = 1; }',
                   G + X + 'void func_0890BB08(void){ D_08A299D0.f0 = 0; D_08A299D0.f4 = 0; D_08A299D0.f8 = 0; D_08A299D0.fC = 0; D_08A299D0.f10 = 0; D_08A299D0.f14 = 0; D_08A299D0.f18 = 0; D_08A299D0.f1C = 0; D_08A299D0.b20 = 0; D_08A299D0.f24 = 0; D_08A299D0.b28 = 0; D_08A299D0.b29 = 1; }'],
 'func_0890C2E0': [X + 'int func_0890C2E0(int a, int al){ return (a + al + 0x58 + al - 1) & -al; }', X + 'unsigned int func_0890C2E0(unsigned int a, unsigned int al){ return (a + al + 0x58 + al - 1) & -al; }',
                   X + 'int func_0890C2E0(int a, int al){ return (a + al + 0x58 + al - 1) & ~(al - 1); }'],
 'func_0890C2FC': ['struct O { int a, b, f8; };\n' + X + 'int func_0890C2FC(O* o){ return o->f8; }'],
 'func_0890C508': [X + 'void* D_08A29A08;\n' + X + 'void func_0890C508(void* f){ D_08A29A08 = f; }'],
 'func_0890D3C4': ['struct N { int a; N* next; int p[4]; char name[1]; };\nstruct L { int a; N* first; };\n' + X + 'L D_08B6C3E0;\n' + X + 'int strcmp(const char*, const char*);\n'
                   + X + 'N* func_0890D3C4(const char* s){ N* n; for (n = D_08B6C3E0.first; n; n = n->next) { if (strcmp(n->name, s) == 0) return n; } return 0; }'],
 'func_0890D670': [X + 'void* memcpy(void*, const void*, unsigned int);\n' + X + 'int func_0890D670(char* base, unsigned int size, void* dst, unsigned int off, unsigned int len){ if (!base) return 0; if (off + len > size) len -= off + len - size; memcpy(dst, base + off, len); return len; }'],
 'func_0890D6E0': [X + 'int func_08984870(int, int, int, int);\n' + X + 'int func_0890D6E0(int a, int b, int c, int d){ return func_08984870(a, b, c, d); }'],
 'func_0890D84C': [X + 'void func_0897C300(int, int*);\n' + X + 'void func_0897C370(int, long long*);\n' + X + 'int func_0890D84C(int x){ long long v; int st; func_0897C300(x, &st); if (st != 2) return -1; func_0897C370(x, &v); return (int)v; }'],
 'func_0890D8AC': [X + 'void func_0897C1E8(int);\n' + X + 'void func_0897C300(int, int*);\n' + X + 'void func_0896E640(void);\n' + X + 'int sceKernelDelayThread(unsigned int);\n'
                   + X + 'void func_0890D8AC(int x){ func_0897C1E8(x); for (;;) { int st; func_0897C300(x, &st); if (!st) break; func_0896E640(); sceKernelDelayThread(10000); } }'],
 'func_0890D900': ['typedef int (*Fn)(int);\n' + X + 'Fn D_08A29A08;\n' + X + 'int func_0890D900(int a, int b){ if (a != -1) return a; if (D_08A29A08) return D_08A29A08(b); return 3; }'],
 'func_0890D93C': [FL + X + 'void func_0890E5AC(F*);\n' + X + 'F* func_0890D93C(F* f){ func_0890E5AC(f); f->f5C = 0; f->f8 = 0; f->fC = 0; f->f10 = 0; f->f58 = 0; f->f68 = 0; f->f6C = 0; return f; }'],
 'func_0890D980': [FL + X + 'F D_08B6C3E0;\n' + X + 'char D_08A29A0C[];\n' + X + 'F* func_0890D93C(F*);\n' + X + 'void func_08987F38(void*);\n' + X + 'void func_0890D980(void){ func_0890D93C(&D_08B6C3E0); func_08987F38(D_08A29A0C); }'],
 'func_0890D9AC': [X + 'void* D_08B6C46C;\n' + X + 'char D_08B6C460[];\n' + X + 'int D_08B6C470;\n' + X + 'void* func_088E4048(int, int);\n' + X + 'void func_088E418C(void*);\n' + X + 'void func_0897AA14(int*);\n' + X + 'void func_0897C4D0(int, int);\n'
                   + X + 'void func_0890D9AC(void){ D_08B6C46C = func_088E4048(0x70, 0x20); func_088E418C(D_08B6C460); func_0897AA14(&D_08B6C470); func_0897C4D0(D_08B6C470, 2); }'],
 'func_0890DA00': [X + 'int D_08B6C470;\n' + X + 'void func_0890D8AC(int);\n' + X + 'void func_0897AC98(int);\n' + X + 'void func_0890DA00(void){ func_0890D8AC(D_08B6C470); func_0897AC98(D_08B6C470); }'],
 'func_0890DA30': [X + 'void func_0890DA30(void){ }'],
 'func_0890DA38': [X + 'char D_08B6C460[];\n' + X + 'void func_088E41F0(void*);\n' + X + 'void func_0890DA38(void){ func_088E41F0(D_08B6C460); }'],
 'func_0890DA58': [FL + X + 'void* D_08B6C46C;\n' + X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n' + X + 'void func_088E41D0(void*);\n' + X + 'void func_088E416C(void*, F*);\n'
                   + X + 'void func_0890DA58(F* f){ if (f) { if (!(f->f40 & 0x10) && f->f50) func_0890E7CC(func_088E1918(f->f54), f->f50); f->f50 = 0; func_088E41D0(f->f60); func_088E416C(D_08B6C46C, f); } }'],
 'func_0890E0F0': [FL + X + 'void func_0890DA58(F*);\n' + X + 'int func_0890E0F0(F* f){ int s; if (!f) return 0; s = f->f44; if (s == 0x32 || s == 0x33) return 0; if (s == 0x14) { f->f44 = 0x32; return 1; } func_0890DA58(f); return 1; }'],
 'func_0890E15C': [X + 'void* func_0890DB94(int);\n' + X + 'int func_0890E0F0(void*);\n' + X + 'int func_0890E15C(int x){ return func_0890E0F0(func_0890DB94(x)); }'],
 'func_0890E4F0': ['typedef void (*Fn)(int, int, void*);\n' + X + 'Fn D_08A29A24;\n' + X + 'int func_0890E4F0(int a, int b, void* c){ if (D_08A29A24) D_08A29A24(a, b, c); return 0; }'],
 'func_0890E530': [X + 'char D_089BE758[];\n' + X + 'int func_0890E4F0(int, int, void*);\n' + X + 'int sceKernelCreateCallback(const char*, int (*)(int, int, void*), void*);\n' + X + 'int scePowerRegisterCallback(int, int);\n'
                   + X + 'int D_08A29A18;\n' + X + 'int D_08A29A1C;\n' + X + 'void* D_08A29A24;\n'
                   + X + 'int func_0890E530(void){ int cb = sceKernelCreateCallback(D_089BE758, func_0890E4F0, 0); int r; D_08A29A18 = cb; if (cb <= 0) return 0; r = scePowerRegisterCallback(-1, cb); D_08A29A1C = r; if (r < 0) return 0; D_08A29A24 = 0; return 1; }'],
 'func_0890E5A0': [X + 'void* D_08A29A24;\n' + X + 'void func_0890E5A0(void* f){ D_08A29A24 = f; }'],
}
