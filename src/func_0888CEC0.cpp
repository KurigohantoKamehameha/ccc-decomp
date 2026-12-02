/* 0x0888CEC0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x20C]; };
extern "C" struct T *D_08A28BE8;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0888D0D4(struct T *);
extern "C" bool func_0888CEC0(void){ if (!D_08A28BE8) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x20C); if (p) { func_0888D0D4(p); r = p; } D_08A28BE8 = r; } return D_08A28BE8 != 0; }

