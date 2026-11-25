/* 0x089146E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; int f4C; };
extern "C" int func_089144D4(int);
extern "C" int func_089141D0(int);
extern "C" int func_089146E4(S1* p0){ func_089144D4(p0->f48); int r1 = func_089141D0(p0->f4C); return r1; }
