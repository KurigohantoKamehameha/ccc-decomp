/* 0x0890E9E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Key repeat: every 4th frame after 8 frames. */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" unsigned char func_0890E91C(Pad*, int, int, unsigned int);
extern "C" unsigned char func_0890E9E8(Pad* p, int i){ return func_0890E91C(p, i, 4, 8); }
