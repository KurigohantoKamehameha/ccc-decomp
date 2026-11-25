/* 0x08969FAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* f4; };
struct S2 { char pad0[0x28]; int f28; };
extern "C" S1* func_088DB4C8(int);
extern "C" int func_0896A0E4(int, int);
extern "C" int func_08969FAC(int p0, int p1){ S1* r0 = func_088DB4C8(p1); if (r0 == 0) { return 0; } int r1 = func_0896A0E4(p0, (((r0->f4->f28 & 0xFFFF) << 16) >> 16)); return r1; }
