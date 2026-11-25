/* 0x0884C70C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08826B4C(int);
extern "C" int func_0884C70C(S1* p0){ int ret = 0x0; if (!(p0 == 0)) { int r0 = func_08826B4C(p0->f0); ret = (0 < r0); } return ret; }
