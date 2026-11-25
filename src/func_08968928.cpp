/* 0x08968928 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { char pad0[0x68]; int f68; };
extern "C" S1* func_08967710();
extern "C" int func_08968928(void){ int ret; S1* r0 = func_08967710(); if (r0 != 0) { ret = r0->f68; } else { ret = -1; } return ret; }
