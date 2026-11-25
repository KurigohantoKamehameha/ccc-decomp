/* 0x08878FEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0[6]; int f18; };
extern "C" int func_08878FEC(S1* p0){ return p0->f0[p0->f18]; }
