/* 0x08896FD4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" struct T *D_08B65500;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0889713C(struct T *, int);
extern "C" bool func_08896FD4(int a){  if (!D_08B65500) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xD0); if (p) { func_0889713C(p, a); r = p; } D_08B65500 = r;  } return D_08B65500 != 0; }
