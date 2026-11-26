/* 0x0897577C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_0897C4A8(int, void*);
extern "C" int func_0897577C(S1* p0){ int l0; func_0897C4A8(p0->f4, (&l0)); return l0; }
