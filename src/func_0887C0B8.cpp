/* 0x0887C0B8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" struct T *D_08B64FA4;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0887C734(struct T *, int, int);
extern "C" bool func_0887C0B8(int a, int b){  if (!D_08B64FA4) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x6260); if (p) { func_0887C734(p, a, b); r = p; } D_08B64FA4 = r;  } return D_08B64FA4 != 0; }
