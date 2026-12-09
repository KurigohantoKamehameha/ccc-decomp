struct O { int f0; int a; void *f8; void *fC; };
int func_08826A4C(int);
void *func_0883E198(struct O *o, int i){ int k = o->f0; void *r = 0; switch (i) { case 0: if (!func_08826A4C(k)) r = o; else r = o->f8; break; case 1: if (!func_08826A4C(k)) r = o->fC; else r = o; break; } return r; }
