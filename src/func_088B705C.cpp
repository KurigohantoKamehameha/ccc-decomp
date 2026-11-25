/* 0x088B705C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B9D74(int, int, int);
extern "C" int func_088B705C(int p0, int p1){ if (p1 < 0) { return 0; } func_088B9D74(p0, p1, -1); return 0x1; }
