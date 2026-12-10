struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" char D_089BE5C0[1];
extern "C" char D_089BE63C[1];
extern "C" int func_08970A00(int, int, const char*, int, const char*, int, int, int*);
extern "C" int Install_OpenSavedDns(void){ G* g = func_0890B188(); const char* t = D_089BE63C; const char* s = D_089BE5C0; int z0 = 0; int z1 = 0; int r = -1; if (g->f14 != 2) r = func_08970A00(g->f0, z0, t, z1, s, g->f4, g->f8, &g->fC); return r; }
