/* 0x08985D00 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x98]; int f98; };
extern "C" int func_089860B8(int);
extern "C" int func_08985D00(S1* p0){ int r0 = func_089860B8(p0->f98); p0->f98 = r0; return r0; }
