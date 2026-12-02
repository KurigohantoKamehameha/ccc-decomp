/* 0x08871F14 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A28778;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0887207C(T *);
extern "C" void func_08872110(T *);
extern "C" void func_08871F14(void){ if (!D_08A28778) { T *r = 0; T *p = (T *)func_088E1994(0x60); if (p) { func_0887207C(p); r = p; } D_08A28778 = r; func_08872110(r); } }
