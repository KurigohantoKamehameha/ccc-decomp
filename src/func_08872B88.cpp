/* 0x08872B88 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x20C]; };
extern "C" struct T *D_08A28780;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08872D70(struct T *);
extern "C" bool func_08872B88(void){ if (!D_08A28780) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x20C); if (p) { func_08872D70(p); r = p; } D_08A28780 = r; } return D_08A28780 != 0; }

