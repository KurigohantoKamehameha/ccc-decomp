/* 0x0896F0D4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int f0; struct S* f4; struct S* f8; }; void func_0896F03C(struct S*, int);
void func_0896F0D4(struct S* s, int a){ if (s == 0) return; if (s->f8) func_0896F0D4(s->f8, a); if (s->f4) func_0896F0D4(s->f4, a); func_0896F03C(s, a); }
