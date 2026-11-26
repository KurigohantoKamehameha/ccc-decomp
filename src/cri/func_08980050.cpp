/* 0x08980050 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x59]; unsigned char f59; };
extern "C" void func_08980050(S1* p0){ p0->f59 = 1; return; }
