/* 0x0897C608 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x74]; int f74; int f78; };
extern "C" void func_0897C608(S1* p0, int p1, int p2){ p0->f74 = p1; p0->f78 = p2; }
