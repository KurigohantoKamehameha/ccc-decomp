/* 0x08894760 — matches SNC 1.2.7503.0 -O2 CPP. */
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28C88; extern "C" P2 D_08B654F8;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088948A0(T *, int);
extern "C" bool func_08894760(int a){ if (!D_08A28C88) { T *r = 0; T *p = (T *)func_088E1994(0x900); if (p) { func_088948A0(p, a); r = p; } D_08A28C88 = r; D_08B654F8.a = 0; D_08B654F8.b = 0; } return D_08A28C88 != 0; }
