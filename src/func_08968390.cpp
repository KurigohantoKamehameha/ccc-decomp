/* 0x08968390 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* func_08967710();
extern "C" void func_08968390(int p0){ S1* r0 = func_08967710(); if (r0 != 0) { r0->f54 = p0; return; } return; }
