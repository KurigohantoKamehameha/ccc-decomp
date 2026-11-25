/* 0x088BC954 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088BC93C();
extern "C" int func_08824830(int);
extern "C" int func_088BC954(void){ int r0 = func_088BC93C(); if (r0 < 0) { return 0; } int r1 = func_08824830(r0); return r1; }
