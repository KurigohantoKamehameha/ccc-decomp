/* 0x08875398 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[2832]; };
extern "C" struct T *D_08B64F80;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088755DC(struct T *, int, int);
extern "C" bool func_08875398(int a, int b){ if (!D_08B64F80) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(2832); if (p) { func_088755DC(p, a, b); r = p; } D_08B64F80 = r; } return D_08B64F80 != 0; }
