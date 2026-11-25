/* 0x0890E8CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Enables or disables pad input; resets the counters when turned off. */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" void func_0890E89C(Pad*);
extern "C" void func_0890E8CC(Pad* p, unsigned char a, unsigned char b){ if (p->b0 != a) { p->b0 = a; if (!b) { if (!a) func_0890E89C(p); else p->f8 = 0xFFFF; } } }
