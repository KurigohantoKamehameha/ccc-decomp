/* 0x0896EDEC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int f0; struct S* f4; struct S* f8; }; void func_0896ED08(struct S*);
void func_0896EDEC(struct S* s){ if (s->f8) func_0896EDEC(s->f8); if (s->f4) func_0896EDEC(s->f4); func_0896ED08(s); }
