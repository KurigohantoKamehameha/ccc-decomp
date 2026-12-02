struct T { char b[944]; };
extern "C" struct T *D_08A28468;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0883CDD8(struct T *, int);
extern "C" bool func_0883C8A4(int a){ if (!D_08A28468) { struct T *r = 0; struct T *p = (struct T *)Mem_New(944); if (p) { func_0883CDD8(p, a); r = p; } D_08A28468 = r; } return D_08A28468 != 0; }
