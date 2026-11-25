/* 0x08898638 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B8AA8[];
extern "C" int func_08898674();
extern "C" int func_089A2B48(int, void*, int);
extern "C" void func_08898638(int p0){ int r0 = func_08898674(); if (r0 == 0) { return; } func_089A2B48((p0 + 764), (&D_089B8AA8), 0); return; }
