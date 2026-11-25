/* 0x08954C50 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x90]; short f90; };
extern "C" int func_08998B90(void*, int);
extern "C" int func_08954C50(S1* p0, int p1){ p0->f90 = (p0->f90 | 0x20); func_08998B90(((char*)p0 + 16), p1); int r1 = func_08998B90(((char*)p0 + 80), p1); return r1; }
