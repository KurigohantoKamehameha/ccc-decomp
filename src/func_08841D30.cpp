/* 0x08841D30 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; char pad4[0x1370]; int f1374; };
extern "C" int func_08826B4C(int);
extern "C" int func_08841D30(S1* p0){ int ret = 0x0; int r0 = func_08826B4C(p0->f0); if (!(r0 > 0)) { if (!(p0->f1374 != 0)) { ret = 0x1; } } return ret; }
