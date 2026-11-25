/* 0x08867998 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x348]; int f348; char pad34C[0x4]; int f350; int f354; };
extern "C" int func_08866618(int, int);
extern "C" S1* func_0884C7F8();
extern "C" int func_08867998(int p0, int p1, int p2, int p3){ if (p1 <= 0) { return 0; } int r0 = func_08866618(p0, p3); if (r0 != 0) { S1* r1 = func_0884C7F8(); if (r1 == 0) { return r0; } r1->f350 = p1; r1->f348 = (r1->f348 | 0x2); r1->f354 = p2; return r0; } return r0; }
