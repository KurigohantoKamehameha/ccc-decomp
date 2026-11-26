/* 0x089789C0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x10]; int f10; };
extern "C" int func_089789C0(S1* p0, int p1){ if (p0->f10 == 0) { return -1; } ((int (*)(int))(p0->f10))(p1); return 0; }
