/* 0x088B70D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B9D74(int, int, int, int);
extern "C" int func_088B70D8(int p0, int p1, int p2){ if (p1 < 0) { return 0; } func_088B9D74(p0, p1, p2, p2); return 0x1; }
