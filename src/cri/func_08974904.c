/* 0x08974904 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct E { int a, b; }; struct S { char pad[8]; struct E e[1]; };
int func_08974904(struct S* p, int i){ return p->e[i].b; }
