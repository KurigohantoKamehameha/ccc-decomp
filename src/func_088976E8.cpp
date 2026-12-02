/* 0x088976E8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08B65510; extern "C" int D_08A28D20;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08897B04(T *, int); extern "C" int func_08897894(int);
extern "C" bool func_088976E8(int a){ if (!D_08B65510 && func_08897894(a)) { T *r = 0; T *p = (T *)func_088E1994(0x940); if (p) { func_08897B04(p, a); r = p; } D_08B65510 = r; D_08A28D20 = -1; } return D_08B65510 != 0; }
