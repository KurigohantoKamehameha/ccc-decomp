struct T;
extern "C" struct T *D_08A29438;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088C48EC(struct T *, int);
extern "C" void func_088C47CC(int a){  if (!D_08A29438) { struct T *p = (struct T *)Mem_New(0x5C); if (p) { func_088C48EC(p, a); } } }
