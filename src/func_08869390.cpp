/* 0x08869390 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08866618(S1*, int);
extern "C" int func_0880B0E8(int, int);
extern "C" int func_08869390(S1* p0, int p1, int p2){ if (p1 < 0) { return 0; } int r0 = func_08866618(p0, p2); if (r0 == 0) { return 0; } func_0880B0E8(p0->f0, p1); return 0; }
