/* 0x088AF6A8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x150]; };
extern "C" struct T *D_08B655AC;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088AF7F4(struct T *);
extern "C" bool func_088AF6A8(void){ if (!D_08B655AC) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x150); if (p) { func_088AF7F4(p); r = p; } D_08B655AC = r; } return D_08B655AC != 0; }

