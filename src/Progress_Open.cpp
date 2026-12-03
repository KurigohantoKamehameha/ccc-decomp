struct T;
extern "C" struct T *g_Progress;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0889713C(struct T *, int);
extern "C" bool Progress_Open(int a){  if (!g_Progress) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { func_0889713C(p, a); r = p; } g_Progress = r;  } return g_Progress != 0; }
