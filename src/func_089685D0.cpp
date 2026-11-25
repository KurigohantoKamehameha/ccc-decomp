/* 0x089685D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; char padC[0x4]; int f10; };
extern "C" S1 D_08B5D228;
extern "C" void func_089685D0(int p0, int p1){ D_08B5D228.f4 = (D_08B5D228.f4 | 0x40000); D_08B5D228.f8 = p0; D_08B5D228.f10 = p1; }
