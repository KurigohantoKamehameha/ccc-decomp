/* 0x0886A8F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08866618(int, int);
extern "C" int func_08841454(int, int, int);
extern "C" int func_0886A8F4(int p0, int p1, int p2, int p3){ int r0 = func_08866618(p0, p3); if (r0 == 0) { return 0; } func_08841454(p0, ((p2 != 0) & 0xFF), p1); return 0; }
