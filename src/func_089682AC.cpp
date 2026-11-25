/* 0x089682AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* func_08967710();
extern "C" void func_089682AC(int p0){ S1* r0 = func_08967710(); if (r0 == 0) { return; } r0->f48 = (r0->f48 | p0); return; }
