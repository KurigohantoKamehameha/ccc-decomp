/* 0x0887A238 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* func_0887A15C();
extern "C" int func_0887A2C8(int, S1*);
extern "C" int func_0887A238(int p0){ S1* r0 = func_0887A15C(); int r1 = func_0887A2C8(p0, r0); if (r1 == 0) { return 0; } return r0->f4; }
