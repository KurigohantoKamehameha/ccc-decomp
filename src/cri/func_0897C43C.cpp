/* 0x0897C43C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0xCD]; unsigned char fCD; };
extern "C" int func_0897C43C(S1* p0, int p1){ p0->fCD = p1; return (0 + 0); }
