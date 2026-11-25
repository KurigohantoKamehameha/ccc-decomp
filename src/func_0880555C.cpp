/* 0x0880555C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_0890C958(int);
extern "C" int func_0880555C(S1* p0){ int r0 = func_0890C958(p0->f0); p0->f0 = 0; return r0; }
