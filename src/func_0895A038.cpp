/* 0x0895A038 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08959A78();
extern "C" int func_08959CD4(int, int, int);
extern "C" void func_0895A038(int p0, int p1){ int r0 = func_08959A78(); if (r0 == 0) { return; } func_08959CD4(r0, p0, p1); return; }
