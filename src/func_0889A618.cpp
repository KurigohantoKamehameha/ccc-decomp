/* 0x0889A618 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" struct T *D_08A28D60;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0889A714(struct T *, int);
extern "C" bool func_0889A618(int a){  if (!D_08A28D60) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xB0); if (p) { func_0889A714(p, a); r = p; } D_08A28D60 = r;  } return D_08A28D60 != 0; }
