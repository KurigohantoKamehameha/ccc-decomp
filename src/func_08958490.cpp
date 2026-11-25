/* 0x08958490 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_089580C8();
extern "C" int func_089580FC(int, int, int, int);
extern "C" void func_08958490(int p0, int p1, int p2){ int r0 = func_089580C8(); if (r0 == 0) { return; } func_089580FC(r0, p0, p1, p2); return; }
