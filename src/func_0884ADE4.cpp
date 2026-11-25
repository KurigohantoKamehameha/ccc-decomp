/* 0x0884ADE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { char pad0[0x44]; int f44; int f48; int f4C; int f50; };
struct S1 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" S1 D_08B5D228;
extern "C" void func_0884ADE4(S2* p0){ p0->f44 = D_08B5D228.f34; p0->f48 = D_08B5D228.f38; p0->f4C = D_08B5D228.f3C; p0->f50 = D_08B5D228.f40; }
