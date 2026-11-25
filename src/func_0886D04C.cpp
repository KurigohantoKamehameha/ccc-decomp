/* 0x0886D04C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08826A4C(int);
extern "C" int func_0886D04C(S1* p0){ if (!(p0->f0 != 0)) { return -1; } int r0 = func_08826A4C(p0->f0); return r0; }
