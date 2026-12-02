/* 0x0889D41C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" struct T *D_08B65538;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0889D798(struct T *, int, int);
extern "C" bool func_0889D41C(int a, int b){  if (!D_08B65538) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x3700); if (p) { func_0889D798(p, a, b); r = p; } D_08B65538 = r;  } return D_08B65538 != 0; }
