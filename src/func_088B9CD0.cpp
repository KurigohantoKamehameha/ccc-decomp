/* 0x088B9CD0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x4]; int f4; };
struct S2 { int f0; };
extern "C" int func_088E4F40(int, int, int);
extern "C" int func_088B9CD0(S1* p0, int p1, S2* p2){ if (p0 == 0) { return 0; } if (p0->f4 == 0) { return 0; } int r0 = func_088E4F40(p0->f4, p1, 0); if (r0 < 0) { return 0; } p2->f0 = r0; return 0x1; }
