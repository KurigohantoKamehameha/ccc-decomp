/* 0x08985574 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x10]; int f10; int f14; };
extern "C" void func_08985574(S1* p0){ if (p0->f10 != 0) { ((int (*)(int))(p0->f10))(p0->f14); return; } return; }
