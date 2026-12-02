/* 0x088A2F64 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x1A0]; };
extern "C" struct T *D_08A28F28;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088A33F0(struct T *);
extern "C" bool func_088A2F64(void){ if (!D_08A28F28) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x1A0); if (p) { func_088A33F0(p); r = p; } D_08A28F28 = r; } return D_08A28F28 != 0; }

