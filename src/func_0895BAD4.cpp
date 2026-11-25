/* 0x0895BAD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int D_08A2B564;
extern "C" int D_08A2B560;
extern "C" int func_0895BAD4(S1* p0){ if (!(p0 == 0)) { p0->f0 = D_08A2B564; } return D_08A2B560; }
