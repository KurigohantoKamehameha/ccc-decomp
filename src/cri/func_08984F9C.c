/* 0x08984F9C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x18]; int cs; }; void criCs_Enter(int); void criCs_Leave(int); void func_08984FE4(struct S*, int);
void func_08984F9C(struct S* s, int a){ criCs_Enter(s->cs); func_08984FE4(s, a); criCs_Leave(s->cs); }
