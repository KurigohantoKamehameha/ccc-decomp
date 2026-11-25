/* 0x088E5E20 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Base offset of the current entry plus a delta, or 0. */
struct B { int a, b, f8; }; struct A { int a; B* b; }; struct M { int a, b, c; A* fC; char pad[0x30 - 0x10]; int f30; };
extern "C" int func_088E5E20(M* m){ if (m->fC) return m->fC->b->f8 + m->f30; return 0; }
