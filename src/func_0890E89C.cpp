/* 0x0890E89C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets the 16 button repeat counters and the held mask (0xFFFF). */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" void func_0890E89C(Pad* p){ int i; for (i = 0; i < 16; i++) { p->e[i].fC = 3; p->e[i].f10 = 0; } p->f8 = 0xFFFF; }
