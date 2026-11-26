/* 0x0897C8A8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O1 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; char pad8[0x4]; int fC; int f10; int f14; int f18; char pad1C[0x4]; int f20; char pad24[0x1C]; int f40; int f44; char pad48[0xC]; int f54; int f58; char pad5C[0x8]; unsigned char f64; char pad65[0x6]; unsigned char f6B; };
extern "C" int func_0897C8A8(S1* p0, int p1, int p2, int p3, int p4, int p5){ p0->fC = 1; p0->f20 = p1; p0->f4 = p2; p0->f40 = p4; p0->f44 = p5; p0->f6B = 0; p0->f54 = 0; p0->f58 = 0; p0->f10 = 0; p0->f14 = 0; p0->f64 = 0; p0->f18 = 0; return 1; }
