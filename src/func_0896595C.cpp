/* 0x0896595C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0[1]; };
extern "C" S1* D_08A2B5F8;
extern "C" int func_0896595C(int p0){ if (D_08A2B5F8 == 0) { return 0; } return D_08A2B5F8->f0[p0]; }
