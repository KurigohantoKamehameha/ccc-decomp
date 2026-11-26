/* 0x0896ECC8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { struct S* f0; struct S* f4; struct S* f8; };
void func_0896ECC8(struct S* s){ struct S* p = s->f0; if (p != 0) { if (p->f4 == s) { p->f4 = s->f4; } else { p->f8 = s->f4; } } if (s->f4 != 0) { s->f4->f0 = p; } s->f0 = 0; s->f4 = 0; s->f8 = 0; }
