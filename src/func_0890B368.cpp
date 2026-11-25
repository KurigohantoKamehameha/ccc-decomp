/* 0x0890B368 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Wraps func_08972DA0 on the state block handle; returns 1 on non-zero result. */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" int func_08972DA0(int, int, int);
extern "C" int func_0890B368(int a, int b){ G* g = func_0890B188(); int r = 0; if (func_08972DA0(g->f0, a, b)) r = 1; return r; }
