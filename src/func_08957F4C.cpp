/* 0x08957F4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" char D_08A1FB48[];
extern "C" S1 D_08B5D228;
extern "C" int func_0890DC54(void*, int, int, int, int);
extern "C" int func_08805734(int, int);
extern "C" int func_08957F4C(void){ func_0890DC54((&D_08A1FB48), 0, -1, 0, 0); D_08B5D228.f4 = 0; int r1 = func_08805734(0x1B, 0); return r1; }
