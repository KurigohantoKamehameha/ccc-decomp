/* 0x088D4594 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A29620;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088D4638(T *, int);
extern "C" void func_088D4594(int a){ if (!D_08A29620 && a >= 0 && a < 9) { T *r = 0; T *p = (T *)func_088E1994(0x170); if (p) { func_088D4638(p, a); r = p; } D_08A29620 = r; } }
