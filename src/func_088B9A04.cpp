/* 0x088B9A04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088E4790(int, int);
extern "C" int func_088B9A70(int, int, int);
extern "C" unsigned char func_088B9A04(int p0, int p1, int p2){ int r0 = func_088E4790(p1, 0x1); if (r0 == 0) { return 0; } func_088B9A70(p0, r0, p2); return 0x1; }
