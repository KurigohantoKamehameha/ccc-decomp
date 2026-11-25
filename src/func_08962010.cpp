/* 0x08962010 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0895DFB8();
extern "C" int func_0895FAE8(int, int, int);
extern "C" void func_08962010(int p0, int p1){ int r0 = func_0895DFB8(); if (r0 == 0) { return; } func_0895FAE8(r0, p0, p1); return; }
