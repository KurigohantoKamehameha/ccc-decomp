/* 0x08978304 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int f0, f4, f8, fC; }; void func_08984CA0(int);
void func_08978304(struct S* s){ if (s->fC != 0) { func_08984CA0(s->fC); s->fC = 0; s->f4 = 0; } if (s->f8 != 0) { func_08984CA0(s->f8); s->f8 = 0; s->f0 = 0; } }
