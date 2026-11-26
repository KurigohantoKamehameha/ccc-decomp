/* 0x0898317C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x4]; int v; };
extern "C" void func_0898317C(S* s, int x){ s->v = x; }
