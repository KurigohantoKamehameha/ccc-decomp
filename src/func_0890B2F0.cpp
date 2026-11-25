/* 0x0890B2F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True while the state block reports busy (+0x18). */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" int func_0890B2F0(void){ G* g = func_0890B188(); int r = 0; if (g->f18 != 0) r = 1; return r; }
