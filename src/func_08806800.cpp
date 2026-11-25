/* 0x08806800 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x7C]; int f7C; };
struct S2 { char pad0[0x4]; int f4; int f8; };
extern "C" S1 D_08AF5E18;
extern "C" S2 D_08B5D228;
extern "C" void func_08806800(int p0){ D_08AF5E18.f7C = p0; D_08B5D228.f8 = -1; D_08B5D228.f4 = (D_08B5D228.f4 | 0x200); }
