/* 0x08976BE8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x4]; void* v; };
extern "C" void func_0898505C(void*);
extern "C" void func_08976BE8(S* s){ func_0898505C(s->v); }
