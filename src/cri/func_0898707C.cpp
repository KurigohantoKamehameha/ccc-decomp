/* 0x0898707C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; char pad4[0x4]; int f8; };
extern "C" int func_0898707C(S1* p0){ int r0 = ((int (*)(int))(p0->f0))(p0->f8); return r0; }
