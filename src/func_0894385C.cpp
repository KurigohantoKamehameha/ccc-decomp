/* 0x0894385C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xD8]; short fD8; };
extern "C" int func_08943878(int);
extern "C" int func_0894385C(S1* p0){ int r0 = func_08943878(p0->fD8); return r0; }
