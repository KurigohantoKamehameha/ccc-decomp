/* 0x0897E1B8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x44]; int f44; };
extern "C" int func_08977070(int);
extern "C" void func_0897E1B8(S1* p0){ if (!(p0 == 0)) { func_08977070(p0->f44); } return; }
