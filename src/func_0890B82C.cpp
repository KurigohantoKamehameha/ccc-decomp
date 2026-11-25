/* 0x0890B82C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Starts utility operation 1 (fails with -1 when already running). */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" char D_089BE5C0[];
extern "C" int func_08970620(int, int, const char*, int, int, int*);
extern "C" int func_0890B82C(void){ G* g = func_0890B188(); const char* s = D_089BE5C0; int r = -1; if (g->f14 != 1) r = func_08970620(g->f0, 0, s, g->f4, g->f8, &g->fC); return r; }
