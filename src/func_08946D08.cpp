/* 0x08946D08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08946A84();
extern "C" float func_08946D08(void){ int r0 = func_08946A84(); if (!((r0 & 0x1) == 0)) { return 1.0f; } return -1.0f; }
