/* 0x089829F4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S2;
struct S1;
struct S2 { short f0; char pad2[0x2]; int f4; int f8; int fC; };
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_089864D0(int, int, int);
extern "C" int func_089866D0(int, int, int);
extern "C" int func_089829F4(S1* p0, S2* p1, int p2){ int r0 = func_089864D0(p0->f8, p2, 0); p1->f0 = r0; int r1 = func_089866D0(p0->f8, p2, 1); p1->f4 = r1; int r2 = func_089866D0(p0->f8, p2, 2); p1->f8 = r2; int r3 = func_089866D0(p0->f8, p2, 3); p1->fC = r3; return 1; }
