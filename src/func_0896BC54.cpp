/* 0x0896BC54 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x48]; };
extern "C" struct T *D_08A2B648;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0896BDA4(struct T *);
extern "C" bool func_0896BC54(void){ if (!D_08A2B648) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x48); if (p) { func_0896BDA4(p); r = p; } D_08A2B648 = r; } return D_08A2B648 != 0; }

