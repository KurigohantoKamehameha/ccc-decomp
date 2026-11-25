/* 0x0894505C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x4]; signed char f4; char pad5[0x3]; short f8; short fA; };
struct S2 { char pad0[0x3]; signed char f3; char pad4[0x4]; short f8; short fA; };
extern "C" float D_08AEFED4;
extern "C" S2* func_089446B0(S1*, int, int, float);
extern "C" void func_0894505C(S1* p0, int p1){ S2* r0 = func_089446B0(p0, p1, 0xC, D_08AEFED4); if (!(r0 == 0)) { if (p0->f8 != r0->f8) { p0->f8 = r0->f8; } else {  } if (p0->fA != r0->fA) { p0->fA = r0->fA; } else {  } p0->f4 = ((p0->f4 & -5) | (((r0->f3 & 0xFF) & 0x1) << 2)); } return; }
