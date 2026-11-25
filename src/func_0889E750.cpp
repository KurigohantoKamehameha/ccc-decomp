/* 0x0889E750 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0889E7AC(int, int, int);
extern "C" int func_0889E750(int p0, int p1){ int r0 = func_0889E7AC(p0, p1, 0); if (r0 != 0) { return r0; } int r1 = func_0889E7AC(p0, p1, 0x1); return r1; }
