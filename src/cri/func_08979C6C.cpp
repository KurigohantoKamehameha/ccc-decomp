/* 0x08979C6C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* D_08A2B6D8;
extern "C" int func_08979C6C(void){ int r0 = ((int (*)(void))(D_08A2B6D8->f4))(); return r0; }
