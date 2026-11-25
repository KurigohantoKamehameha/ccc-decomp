/* 0x0890E63C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Heap user constructor: vtable D_08A2D050, heap id 3, alignment 16. */
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" Hp* func_0890E63C(Hp* h){ h->vt = D_08A2D050; h->f0 = 0; h->f4 = 0; h->f8 = 0; h->bC = 0; h->bD = 0; h->f14 = 3; h->f10 = 0x10; return h; }
