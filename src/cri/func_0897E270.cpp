/* 0x0897E270 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x40]; int f40; };
extern "C" int func_0897E270(S1* p0, int p1){ int l0; if ((((unsigned int)p0 < 1) | ((unsigned int)p1 < 1)) == 0) { int r0 = ((int (*)(int, void*))(p0->f40))(p1, (&l0)); return ((r0 != 0) ? 0 : l0); } return 0; }
