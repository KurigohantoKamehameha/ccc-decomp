/* 0x08975F98 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[0x168]; int v; };
extern "C" int func_08975F98(S* s){ return s->v; }
