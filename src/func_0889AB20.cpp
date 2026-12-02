/* 0x0889AB20 — matches SNC 1.2.7503.0 -O2 CPP. */
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28D70; extern "C" P2 D_08B65530;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0889AE04(T *, int, int, int);
extern "C" bool func_0889AB20(int a, int b, int c){ if (!D_08A28D70) { T *r = 0; T *p = (T *)func_088E1994(0x2C0); if (p) { func_0889AE04(p, a, b, c); r = p; } D_08A28D70 = r; D_08B65530.a = 0; D_08B65530.b = 0; } return D_08A28D70 != 0; }
