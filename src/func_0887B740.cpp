struct T;
extern "C" struct T *D_08A289C4;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0887B940(struct T *, int, int, int);
extern "C" void func_0887B740(int a, int b, int c){  if (!D_08A289C4) { struct T *p = (struct T *)Mem_New(0x5C); if (p) { func_0887B940(p, a, b, c); } } }
