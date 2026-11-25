/* 0x0890E978 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Key repeat with acceleration: every 2nd frame after 16 frames, every frame after 32. */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" unsigned char func_0890E91C(Pad*, int, int, unsigned int);
extern "C" unsigned char func_0890E978(Pad* p, int i){ if (p->e[i].f10 < 0x20) return func_0890E91C(p, i, 2, 0x10); return func_0890E91C(p, i, 1, 0); }
