/* 0x08943A70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" S1 D_08B6C790;
extern "C" void func_08943A70(int p0){ D_08B6C790.f100 = p0; }
