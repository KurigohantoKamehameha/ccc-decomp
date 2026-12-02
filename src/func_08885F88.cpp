/* 0x08885F88 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A28B10;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088864D8(T *, int, int, int);
extern "C" void func_08885F88(int a, int b){ if (!D_08A28B10 && b > 0) { T *r = 0; T *p = (T *)func_088E1994(0x230); if (p) { func_088864D8(p, a, b, 1); r = p; } D_08A28B10 = r; } }
