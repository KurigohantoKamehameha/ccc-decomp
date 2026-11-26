/* 0x0898362C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x82]; unsigned short v; };
extern "C" unsigned short func_0898362C(S* s){ return s->v; }
