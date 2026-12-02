/* 0x0884C75C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A285E4;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08853334(T *, int);
extern "C" void func_0883FAEC(void);
extern "C" bool func_0884C75C(int a){ if (!D_08A285E4) { func_0883FAEC(); T *r = 0; T *p = (T *)func_088E1994(0x45C); if (p) { func_08853334(p, a); r = p; } D_08A285E4 = r; } return D_08A285E4 != 0; }
