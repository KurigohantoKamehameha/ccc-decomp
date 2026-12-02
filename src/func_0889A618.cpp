struct T;
extern "C" struct T *D_08A28D60;
extern "C" void *Mem_New(unsigned);
extern "C" void Reizyu_LoadAssets(struct T *, int);
extern "C" bool func_0889A618(int a){  if (!D_08A28D60) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xB0); if (p) { Reizyu_LoadAssets(p, a); r = p; } D_08A28D60 = r;  } return D_08A28D60 != 0; }
