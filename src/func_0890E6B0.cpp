/* 0x0890E6B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Allocates from the object's heap with its alignment (file D_089BE770, line 0x120). */
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" char D_089BE770[];
extern "C" void* func_088E1918(int);
extern "C" void* func_0890E784(void*, unsigned int, int, int, const char*, int);
extern "C" void* func_0890E6B0(Hp* h, unsigned int size){ return func_0890E784(func_088E1918(h->f14), size, 3, h->f10, D_089BE770, 0x120); }
