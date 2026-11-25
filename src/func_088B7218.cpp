/* 0x088B7218 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B894C(int);
extern "C" int func_088B71E4(int, int, int);
extern "C" int func_088B7218(int p0, int p1, int p2){ int r0 = func_088B894C(p0); if (r0 < 0) { return 0; } int r1 = func_088B71E4(p0, r0, p2); return r1; }
