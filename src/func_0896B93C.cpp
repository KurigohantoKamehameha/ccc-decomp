/* 0x0896B93C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x48]; };
extern "C" struct T *D_08A2B640;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0896BB04(struct T *);
extern "C" bool func_0896B93C(void){ if (!D_08A2B640) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x48); if (p) { func_0896BB04(p); r = p; } D_08A2B640 = r; } return D_08A2B640 != 0; }

