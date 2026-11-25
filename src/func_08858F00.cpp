/* 0x08858F00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x86C]; int f86C; };
extern "C" int func_08825808();
extern "C" void func_08858F00(S1* p0){ int r0 = func_08825808(); if (r0 != -1) { p0->f86C = r0; } else {  } return; }
