/* 0x0898625C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x30]; int v; };
extern "C" int func_0898625C(S* s){ return s->v; }
