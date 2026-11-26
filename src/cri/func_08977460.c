/* 0x08977460 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int cs; }; void criCs_Enter(int); void criCs_Leave(int); void func_089774B8(struct S*, int, int);
void func_08977460(struct S* s, int a, int b){ criCs_Enter(s->cs); func_089774B8(s, a, b); criCs_Leave(s->cs); }
