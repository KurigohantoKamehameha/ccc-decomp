struct T;
extern "C" struct T *g_Sg;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0889D798(struct T *, int, int);
extern "C" bool Sg_Open(int a, int b){  if (!g_Sg) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x3700); if (p) { func_0889D798(p, a, b); r = p; } g_Sg = r;  } return g_Sg != 0; }
