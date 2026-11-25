/* 0x0890E674 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Heap user deleting destructor. */
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" void func_088E1B34(void*);
extern "C" void func_0890E674(Hp* h, int flag){ if (h) { h->vt = D_08A2D050; h->f0 = 0; h->f4 = 0; if (flag & 1) func_088E1B34(h); } }
