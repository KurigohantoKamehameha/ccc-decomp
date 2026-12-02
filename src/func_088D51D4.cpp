/* 0x088D51D4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xE0]; };
struct P2 { int a, b; };
extern "C" struct T *D_08A29628;
extern "C" struct P2 D_08B65660;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088D5388(struct T *);
extern "C" bool func_088D51D4(void){ if (!D_08A29628) { D_08B65660.a = 0; D_08B65660.b = 0; struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xE0); if (p) { func_088D5388(p); r = p; } D_08A29628 = r; } return D_08A29628 != 0; }

