/* 0x088B53E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x98]; int f98; int f9C; int fA0; int fA4; };
extern "C" void func_088B53E0(S1* p0, int p1, int p2, int p3){ p0->fA0 = p1; p0->fA4 = p2; p0->f98 = 0; p0->f9C = p3; }
