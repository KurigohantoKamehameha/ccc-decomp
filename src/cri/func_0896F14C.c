struct S { int f0; struct S* f4; struct S* f8; void (*fC)(struct S*); char p[0x2C]; int f3C; };
void func_0896F14C(struct S* s){ if (s == 0) return; if (s->f8) func_0896F14C(s->f8); if (s->f4) func_0896F14C(s->f4); if (s->fC) { s->fC(s); s->fC = 0; s->f3C = 0; } }
