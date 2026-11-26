import runpy
B = runpy.run_path('work/b35.py'); G = B['G']; X = B['X']
IO = X + 'int sceIoIoctl(int, unsigned int, void*, int, void*, int);\n' + X + 'char D_089BE5B0[];\n'
CANDS = {
 'func_0890B144': [IO + X + v for v in [
   'int func_0890B144(int fd){ return sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0) ? -1 : 0; }',
   'int func_0890B144(int fd){ int r = sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0); return r != 0 ? -1 : 0; }',
   'int func_0890B144(int fd){ int r = sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0); int ret = 0; if (r != 0) ret = -1; return ret; }',
   'int func_0890B144(int fd){ int ret = 0; int r = sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0); if (r) ret = -1; return ret; }']],
 'func_0890B2F0': [G + X + v for v in [
   'int func_0890B2F0(void){ return func_0890B188()->f18 ? 1 : 0; }',
   'bool func_0890B2F0(void){ return func_0890B188()->f18 != 0; }',
   'int func_0890B2F0(void){ int r = 0; if (func_0890B188()->f18) r = 1; return r; }',
   'int func_0890B2F0(void){ G* g = func_0890B188(); int r = 0; if (g->f18 != 0) r = 1; return r; }']],
 'func_0890B368': [G + X + 'int func_08972DA0(int, int, int);\n' + X + v for v in [
   'int func_0890B368(int a, int b){ return func_08972DA0(func_0890B188()->f0, a, b) ? 1 : 0; }',
   'bool func_0890B368(int a, int b){ return func_08972DA0(func_0890B188()->f0, a, b) != 0; }',
   'int func_0890B368(int a, int b){ G* g = func_0890B188(); int r = 0; if (func_08972DA0(g->f0, a, b)) r = 1; return r; }',
   'int func_0890B368(int a, int b){ int r = 0; G* g = func_0890B188(); if (func_08972DA0(g->f0, a, b) != 0) r = 1; return r; }']],
 'func_0890B82C': [G + X + 'char D_089BE5C0[];\n' + X + 'int func_08970620(int, int, const char*, int, int, int*);\n' + X + v for v in [
   'int func_0890B82C(void){ G* g = func_0890B188(); const char* s = D_089BE5C0; int r = -1; if (g->f14 != 1) r = func_08970620(g->f0, 0, s, g->f4, g->f8, &g->fC); return r; }',
   'int func_0890B82C(void){ G* g = func_0890B188(); int r = -1; if (g->f14 != 1) r = func_08970620(g->f0, 0, D_089BE5C0, g->f4, g->f8, &g->fC); return r; }',
   'int func_0890B82C(void){ G* g = func_0890B188(); const char* s = D_089BE5C0; if (g->f14 == 1) return -1; return func_08970620(g->f0, 0, s, g->f4, g->f8, &g->fC); }']],
 'func_0890B880': [G + X + 'char D_089BE5C0[];\n' + X + 'char D_089BE63C[];\n' + X + 'int func_08970A00(int, int, const char*, int, const char*, int, int, int*);\n' + X + v for v in [
   'int func_0890B880(void){ G* g = func_0890B188(); const char* t = D_089BE63C; const char* s = D_089BE5C0; int r = -1; if (g->f14 != 2) r = func_08970A00(g->f0, 0, t, 0, s, g->f4, g->f8, &g->fC); return r; }',
   'int func_0890B880(void){ G* g = func_0890B188(); const char* s = D_089BE5C0; const char* t = D_089BE63C; int r = -1; if (g->f14 != 2) r = func_08970A00(g->f0, 0, t, 0, s, g->f4, g->f8, &g->fC); return r; }',
   'int func_0890B880(void){ G* g = func_0890B188(); int r = -1; if (g->f14 != 2) r = func_08970A00(g->f0, 0, D_089BE63C, 0, D_089BE5C0, g->f4, g->f8, &g->fC); return r; }']],
 'func_0890B6E8': [G + X + 'void* D_08A29B10;\n' + X + 'int func_08914714(void*);\n' + X + 'void* func_088E11BC(void);\n' + X + 'int func_088E12E4(void*);\n' + X + v for v in [
   'int func_0890B6E8(void){ if (!func_0890B188()->b29) { void* p = D_08A29B10; if (p) return func_08914714(p); } else { void* v = func_088E11BC(); if (v) return func_088E12E4(v); } return 0; }',
   'int func_0890B6E8(void){ void* p; if (func_0890B188()->b29) { p = func_088E11BC(); if (p) return func_088E12E4(p); return 0; } p = D_08A29B10; if (p) return func_08914714(p); return 0; }']],
}
