/* 0x088B9834 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { unsigned char f0; };
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1 D_08B5D228;
extern "C" void func_088B9834(S2* p0){ p0->f0 = ((D_08B5D228.f4 & 0x100000) != 0); D_08B5D228.f4 = (D_08B5D228.f4 | 0x100000); }
