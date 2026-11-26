/* 0x08977314 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int f0; char p[0x50]; int f54; char q[4]; }; void func_08984744(int); void func_0897A54C(int); void func_0898D2BC(void*, int, int);
void func_08977314(struct S* s){ if (s->f54) { func_0897A54C(s->f54); s->f54 = 0; } if (s->f0) { func_08984744(s->f0); s->f0 = 0; } func_0898D2BC(s, 0, 0x5C); }
