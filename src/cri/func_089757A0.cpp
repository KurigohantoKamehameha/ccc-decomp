/* 0x089757A0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x19C]; int v; };
extern "C" void func_089757A0(S* s, int x){ s->v = x; }
