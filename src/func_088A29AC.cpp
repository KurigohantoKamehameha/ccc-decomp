/* 0x088A29AC — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x108]; };
extern "C" struct T *D_08A28F20;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088A2B58(struct T *);
extern "C" bool func_088A29AC(void){ if (!D_08A28F20) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x108); if (p) { func_088A2B58(p); r = p; } D_08A28F20 = r; } return D_08A28F20 != 0; }

