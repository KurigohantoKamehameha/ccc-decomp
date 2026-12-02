/* 0x088CD6FC — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x5F0]; };
extern "C" struct T *D_08B65650;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088D0BA8(struct T *);
extern "C" bool func_088CD6FC(void){ if (!D_08B65650) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x5F0); if (p) { func_088D0BA8(p); r = p; } D_08B65650 = r; } return D_08B65650 != 0; }

