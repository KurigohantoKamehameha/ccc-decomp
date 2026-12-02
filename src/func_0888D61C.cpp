/* 0x0888D61C — matches SNC 1.2.7503.0 -O2 CPP. */
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28C00; extern "C" P2 D_08B654E0;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0888D75C(T *, int);
extern "C" bool func_0888D61C(int a){ if (!D_08A28C00) { D_08B654E0.a = 0; D_08B654E0.b = 0; T *r = 0; T *p = (T *)func_088E1994(0xE0); if (p) { func_0888D75C(p, a); r = p; } D_08A28C00 = r; } return D_08A28C00 != 0; }
