/* 0x089763C0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x1A8]; int f1A8, f1AC, f1B0; char q[4]; long long f1B8; }; void func_0897C424(int, int); void func_0897C1E8(int); void func_0897AC98(int);
void func_089763C0(struct S* s){ if (s->f1A8) { func_0897C424(s->f1A8, 0); func_0897C1E8(s->f1A8); func_0897AC98(s->f1A8); } s->f1A8 = 0; s->f1AC = 0; s->f1B0 = 0; s->f1B8 = 0; }
