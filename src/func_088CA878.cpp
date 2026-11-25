/* 0x088CA878 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088CA794();
extern "C" int strlen(int);
extern "C" int func_088CA878(void){ int r0 = func_088CA794(); if (r0 == 0) { return 0; } int r1 = strlen(r0); if (r1 <= 0) { return 0; } return r0; }
