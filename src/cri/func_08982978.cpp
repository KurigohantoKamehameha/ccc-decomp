/* 0x08982978 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S2;
struct S1;
struct S2 { int f0; int f4; int f8; };
struct S1 { char pad0[0x4]; int f4; };
extern "C" char D_08A24A60[1];
extern "C" int func_08980A68(int, int, void*);
extern "C" int func_089866D0(int, int, int);
extern "C" int func_08982978(S1* p0, S2* p1, int p2){ int r0 = func_08980A68(p0->f4, p2, (&D_08A24A60)); p1->f0 = r0; int r1 = func_089866D0(p0->f4, p2, 1); p1->f4 = r1; int r2 = func_089866D0(p0->f4, p2, 2); p1->f8 = r2; return 1; }
