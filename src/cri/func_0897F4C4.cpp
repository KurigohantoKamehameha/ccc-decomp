/* 0x0897F4C4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x90]; int f90; };
extern "C" void func_0897FCA4(S1*);
extern "C" void func_0897FD8C();
extern "C" void func_08985F94(int);
extern "C" void func_0897F4C4(S1* p0){ if (p0->f90 == 1) { do { func_0897FCA4(p0); func_0897FD8C(); func_08985F94(10); } while (p0->f90 == 1); return; } return; }
