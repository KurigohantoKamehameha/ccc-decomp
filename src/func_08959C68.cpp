/* 0x08959C68 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1 D_08B5D228;
extern "C" int func_08874024(int, int);
extern "C" int func_0887402C(int, int);
extern "C" int func_08873E34(int, int, int);
extern "C" int func_08959C68(int p0, int p1){ func_08874024((p0 + 80), 0); func_0887402C((p0 + 80), 0x4); int r2 = func_08873E34((p0 + 80), p1, 0); D_08B5D228.f4 = (D_08B5D228.f4 | 0x100000); return r2; }
