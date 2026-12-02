/* 0x08893940 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xD0]; };
extern "C" struct T *D_08A28C70;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08893C74(struct T *);
extern "C" bool func_08893940(void){ if (!D_08A28C70) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xD0); if (p) { func_08893C74(p); r = p; } D_08A28C70 = r; } return D_08A28C70 != 0; }

