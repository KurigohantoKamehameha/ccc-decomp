/* 0x088061D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" S1 D_08B5D228;
extern "C" int func_0896ACBC(int);
extern "C" int func_088057A0(int);
extern "C" int func_088061D4(int p0){ int r0 = func_0896ACBC(D_08B5D228.f1C); int r1 = func_088057A0((((r0 + r0) + p0) + 4421)); return r1; }
