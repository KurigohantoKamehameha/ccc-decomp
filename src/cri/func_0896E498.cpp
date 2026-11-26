/* 0x0896E498 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S2;
struct S1;
struct S2 { int f0; };
struct S1 { char pad0[0x4]; int f4; char pad8[0x4]; int fC; int f10; char pad14[0x4]; int f18; };
extern "C" int func_089782F8(int);
extern "C" void func_0896E498(S1* p0, S2* p1){ int r0 = func_089782F8(p0->fC); p1->f0 = ((((p0->f4 + p0->f18) + r0) + p0->f10) + 1); return; }
