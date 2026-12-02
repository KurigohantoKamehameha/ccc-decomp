struct T;
extern "C" struct T *D_08B65500;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0889713C(struct T *, int);
extern "C" bool Progress_Open(int a){  if (!D_08B65500) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { func_0889713C(p, a); r = p; } D_08B65500 = r;  } return D_08B65500 != 0; }
