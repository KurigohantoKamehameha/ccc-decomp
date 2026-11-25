/* 0x0886BB80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" S1 D_08B5D228;
extern "C" int func_08866618(int, int);
extern "C" int func_0886BB80(int p0, int p1, int p2, int p3, int p4, int p5){ int r0 = func_08866618(p0, p5); if (r0 == 0) { return 0; } D_08B5D228.f34 = p1; D_08B5D228.f38 = p2; D_08B5D228.f3C = p3; D_08B5D228.f40 = p4; return 0x1; }
