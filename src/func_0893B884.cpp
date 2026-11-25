/* 0x0893B884 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x24]; S2* f24; };
struct S2 { char pad0[0xC]; int fC; };
extern "C" int func_0893B884(S1* p0){ if (!(p0->f24 != 0)) { return -1; } return p0->f24->fC; }
