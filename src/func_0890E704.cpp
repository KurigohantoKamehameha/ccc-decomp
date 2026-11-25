/* 0x0890E704 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Frees memory back to the object's heap. */
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_0890E704(Hp* h, void* p){ func_0890E7CC(func_088E1918(h->f14), p); }
