/* 0x08968714 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08967710();
extern "C" int func_08969A04(int, int, int, int, int, float);
extern "C" void func_08968714(int p0, int p1, int p2, int p3, float x0){ int r0 = func_08967710(); if (r0 == 0) { return; } if (p0 == 0) { return; } if (p1 == 0) { return; } func_08969A04(r0, p0, p1, p2, p3, x0); return; }
