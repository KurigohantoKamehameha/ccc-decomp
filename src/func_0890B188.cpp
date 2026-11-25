/* 0x0890B188 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Returns the save/system state block D_08A299D0. */
struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* func_0890B188(void);
extern "C" G D_08A299D0;
extern "C" G* func_0890B188(void){ return &D_08A299D0; }
