/* 0x088B700C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B894C(int);
extern "C" int func_088B6FB0(int, int, int, int);
extern "C" int func_088B700C(int p0, int p1, int p2, int p3){ int r0 = func_088B894C(p0); int r1 = func_088B6FB0(p0, r0, p2, p3); return r1; }
