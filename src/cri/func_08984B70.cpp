/* 0x08984B70 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; int f4; int f8; };
extern "C" void func_08984B70(int p0, int p1, S1* p2){ p2->f0 = p0; p2->f4 = p0; p2->f8 = p1; }
