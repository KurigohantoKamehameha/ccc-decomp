/* 0x089683C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x58]; int f58; };
extern "C" S1* func_08967710();
extern "C" void func_089683C0(int p0){ S1* r0 = func_08967710(); if (r0 != 0) { r0->f58 = p0; return; } return; }
