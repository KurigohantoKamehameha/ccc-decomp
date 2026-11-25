/* 0x0886CDEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08827C64(int, int);
extern "C" int func_08826C34(int, int);
extern "C" int func_08827D6C(int, int, int);
extern "C" int func_0886CDEC(S1* p0){ int r0 = func_08827C64(p0->f0, 0); func_08826C34(p0->f0, r0); int r2 = func_08827D6C(p0->f0, 0, 0); return r2; }
