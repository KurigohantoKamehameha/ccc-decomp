/* 0x088160FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08826A4C();
extern "C" int func_088160FC(void){ int r0 = func_08826A4C(); if (r0 != 0x2) { return 0x2; } return 0x384; }
