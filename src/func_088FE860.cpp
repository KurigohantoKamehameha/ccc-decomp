/* 0x088FE860 — matches SNC 1.2.7503.0 -O2 CPP. */
struct Q { char pad[0xC]; int fC; };
struct E { char pad[0xC]; Q *fC; };
extern "C" int func_088FD684(void *); extern "C" E *func_088FD5D4(void *, int); extern "C" int func_088FE7E0(void *, int); extern "C" int func_088FE820(void *, int);
extern "C" void func_0890992C(int, int, int);
extern "C" void func_088FE860(void *m, int i){ int n = func_088FD684(m); if (i >= 0 && i < n) { E *e = func_088FD5D4(m, i); if (e && e->fC) { int a = func_088FE7E0(m, i); func_0890992C(a, func_088FE820(m, i), e->fC->fC); } } }
