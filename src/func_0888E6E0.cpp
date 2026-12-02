/* 0x0888E6E0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T; struct P2 { int a, b; };
extern "C" T *D_08A28C30; extern "C" P2 D_08B654E8;
extern "C" void *func_088E1994(unsigned); extern "C" void func_0888EA0C(T *);
extern "C" bool func_0888E6E0(void){ if (!D_08A28C30) { T *r = 0; T *p = (T *)func_088E1994(0xD0); if (p) { func_0888EA0C(p); r = p; } D_08A28C30 = r; D_08B654E8.a = 0; D_08B654E8.b = 0; } return D_08A28C30 != 0; }
