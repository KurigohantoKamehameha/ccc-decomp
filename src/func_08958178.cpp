/* 0x08958178 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xE8]; int fE8; };
extern "C" int func_089583A0(S1*, int, int);
extern "C" int func_08958178(S1* p0, int p1){ int r0 = func_089583A0(p0, 0, 0); if (p1 == 0) { return r0; } p0->fE8 = 0x2; return r0; }
