/* 0x0896B21C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" S1 D_08B5D228;
extern "C" int func_0896B21C(void){ if ((D_08B5D228.f1C < 32) != 0) { return 0; } if ((D_08B5D228.f1C < 34) == 0) { return 0; } return 0x1; }
