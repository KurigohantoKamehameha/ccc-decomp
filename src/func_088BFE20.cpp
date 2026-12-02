/* 0x088BFE20 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xD0]; };
struct P2 { int a, b; };
extern "C" struct T *D_08A293F0;
extern "C" struct P2 D_08B655C8;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088BFF7C(struct T *);
extern "C" bool func_088BFE20(void){ if (!D_08A293F0) { D_08B655C8.a = 0; D_08B655C8.b = 0; struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xD0); if (p) { func_088BFF7C(p); r = p; } D_08A293F0 = r; } return D_08A293F0 != 0; }

