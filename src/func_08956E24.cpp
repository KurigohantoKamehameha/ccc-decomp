/* 0x08956E24 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S3;
struct S1 { char pad0[0xC]; int fC; int f10; };
struct S2 { int f0; };
struct S3 { int f0; };
extern "C" void func_08956E24(S1* p0, S2* p1, S3* p2){ if (p0 == 0) { return; } if (p1 == 0) { return; } if (p2 == 0) { return; } p1->f0 = p0->fC; p2->f0 = p0->f10; return; }
