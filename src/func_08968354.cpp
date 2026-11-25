/* 0x08968354 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* func_08967710();
extern "C" int func_08968354(int p0){ int ret; S1* r0 = func_08967710(); if (r0 == 0) { ret = 0x0; } else { ret = ((r0->f48 & p0) != 0); } return ret; }
