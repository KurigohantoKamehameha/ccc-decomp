/* 0x089855A4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x34]; void* v; };
extern "C" void criThread_SetPriority(void*);
extern "C" void func_089855A4(S* s){ criThread_SetPriority(s->v); }
