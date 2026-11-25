/* 0x0886B900 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x50]; int f50; int f54; int f58; };
extern "C" S1 D_08B5D228;
extern "C" int func_08866618(int, int);
extern "C" int func_0886B900(int p0, int p1, int p2, int p3, int p4){ int r0 = func_08866618(p0, p4); if (r0 == 0) { return r0; } D_08B5D228.f50 = p1; D_08B5D228.f54 = p2; D_08B5D228.f58 = p2; return r0; }
