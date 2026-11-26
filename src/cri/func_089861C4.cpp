/* 0x089861C4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x2C]; unsigned short v; };
extern "C" unsigned short func_089861C4(S* s){ return s->v; }
