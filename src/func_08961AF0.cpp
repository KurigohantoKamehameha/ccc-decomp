/* 0x08961AF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0895DFB8();
extern "C" int func_0895F3C8(int, int, int);
extern "C" void func_08961AF0(int p0, int p1){ if (p0 < 0) { return; } int r0 = func_0895DFB8(); if (r0 == 0) { return; } func_0895F3C8(r0, p0, p1); return; }
