/* 0x08976C50 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x4]; void* v; };
extern "C" void func_0898528C(void*);
extern "C" void func_08976C50(S* s){ func_0898528C(s->v); }
