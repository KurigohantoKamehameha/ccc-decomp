struct LR { int id; int f4; void *f8; void *fC; void *f10; void *f14; };
extern struct LR g_LayoutRes[];
extern char func_0893A76C[];
void func_088E1B68(void *); void __vec_delete(void *, int, int, void *, int, int);
void func_088E4630(int i){ struct LR *r = &g_LayoutRes[i]; if (r->fC) { if (r->f10) { func_088E1B68(r->f10); r->f10 = 0; } if (r->f14) { func_088E1B68(r->f14); r->f14 = 0; } func_088E1B68(r->f8); __vec_delete(r->fC, -1, 0xE0, func_0893A76C, 1, 0); r->f8 = 0; r->fC = 0; r->id = -1; r->f4 = 0; } }
