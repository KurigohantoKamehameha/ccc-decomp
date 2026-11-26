/* 0x0898363C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x8C]; unsigned char v; };
extern "C" unsigned char func_0898363C(S* s){ return s->v; }
