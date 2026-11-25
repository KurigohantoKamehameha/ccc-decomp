/* 0x08959F20 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08959A78();
extern "C" int func_08959ABC(int, int, int, int);
extern "C" void func_08959F20(int p0, int p1, int p2){ int r0 = func_08959A78(); if (r0 == 0) { return; } func_08959ABC(r0, p0, p1, p2); return; }
