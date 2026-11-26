/* 0x08971754 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x20]; int f20; char q[8]; int f2C; }; int func_08984348(int*, int); void func_08971264(struct S*); void func_08971708(int, struct S*);
void func_08971754(int a, struct S* s){ if (func_08984348(&s->f2C, 1) != 0) return; if (s->f20 == 3) func_08971708(a, s); else if (s->f20 != 2) func_08971264(s); func_08984348(&s->f2C, 0); }
