/* 0x0895BCAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_0895BAC8();
extern "C" S1* func_088DB374(int);
extern "C" int func_0895BCAC(void){ int r0 = func_0895BAC8(); if (r0 == 0) { return 0; } S1* r1 = func_088DB374(r0); if (r1 == 0) { return 0; } return r1->fC; }
