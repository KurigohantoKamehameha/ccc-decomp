/* 0x0883C8A4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[944]; };
extern "C" struct T *D_08A28468;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0883CDD8(struct T *, int);
extern "C" bool func_0883C8A4(int a){ if (!D_08A28468) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(944); if (p) { func_0883CDD8(p, a); r = p; } D_08A28468 = r; } return D_08A28468 != 0; }
