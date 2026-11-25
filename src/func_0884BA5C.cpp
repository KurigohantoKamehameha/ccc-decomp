/* 0x0884BA5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* func_0884C7F8();
extern "C" int func_0884BA5C(void){ S1* r0 = func_0884C7F8(); if (r0 == 0) { return 0; } if ((r0->f54 & 0x40) == 0) { return 0; } return 0x1; }
