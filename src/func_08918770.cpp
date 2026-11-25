/* 0x08918770 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* f4; char pad8[0x8]; int f10; };
struct S2 { int f0[1]; };
extern "C" int func_08918660(S1*, int, S2*);
extern "C" int func_08918770(S1* p0){ func_08918660(p0, p0->f4->f0[p0->f10], p0->f4); return 0; }
