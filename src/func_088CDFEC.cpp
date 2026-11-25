/* 0x088CDFEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088B6B50(int, int, int, int);
extern "C" int func_089A4900(int, int);
extern "C" int func_088CDFEC(int p0){ func_088B6B50((p0 + 80), 0x5, 0x1, 0); int r1 = func_089A4900((p0 + 272), 0x2); return r1; }
