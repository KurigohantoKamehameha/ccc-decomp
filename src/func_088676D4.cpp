/* 0x088676D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x348]; int f348; int f34C; };
extern "C" S1* func_0884C7F8();
extern "C" int func_08866618(int, int);
extern "C" int func_088676D4(int p0, int p1, int p2){ if (p1 <= 0) { return 0; } S1* r0 = func_0884C7F8(); if (r0 == 0) { return 0; } int r1 = func_08866618(p0, p2); if (r1 != 0) { r0->f34C = p1; r0->f348 = (r0->f348 | 0x1); return r1; } return r1; }
