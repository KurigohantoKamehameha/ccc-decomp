/* 0x0884BFF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xBC]; int fBC; };
extern "C" S1* func_0884C7F8();
extern "C" int func_0884BA5C(int);
extern "C" int func_0884BFF0(void){ S1* r0 = func_0884C7F8(); if (r0 == 0) { return 0; } if (r0->fBC <= 0) { return 0; } int r1 = func_0884BA5C(r0->fBC); if (r1 != 0) { return 0; } return 0x1; }
