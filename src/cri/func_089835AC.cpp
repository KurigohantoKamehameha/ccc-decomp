/* 0x089835AC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x80]; unsigned short v; };
extern "C" unsigned short func_089835AC(S* s){ return s->v; }
