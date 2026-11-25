/* 0x089180F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08916E30(int, int);
extern "C" int func_089180F0(S1* p0){ func_08916E30(p0->fC, 0x10); return 0; }
