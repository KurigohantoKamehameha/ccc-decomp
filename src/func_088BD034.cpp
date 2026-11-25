/* 0x088BD034 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088BD080();
extern "C" int func_088057A0(int);
extern "C" int func_088BD034(void){ int r0 = func_088BD080(); if (r0 < 0) { return 0; } int r1 = func_088057A0(r0); if (r1 == 0) { return 0; } return 0x1; }
