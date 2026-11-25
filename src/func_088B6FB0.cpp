/* 0x088B6FB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B9C38(int, int, int, int, int, int);
extern "C" int func_088B6FB0(int p0, int p1, int p2, int p3){ if (p1 < 0) { return 0; } int r0 = func_088B9C38(p0, p1, p2, p3, p2, p3); return r0; }
