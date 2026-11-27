/* 0x0887C3AC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x8]; int f8[1]; };
extern "C" S1 D_08B64FA8;
extern "C" int func_0887C3AC(int p0){ if (p0 < 0) { return 0; } if ((p0 < 8) == 0) { return 0; } return D_08B64FA8.f8[p0]; }
