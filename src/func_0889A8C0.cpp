/* 0x0889A8C0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xB0]; };
extern "C" struct T *D_08A28D68;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0889A9B0(struct T *);
extern "C" bool func_0889A8C0(void){ if (!D_08A28D68) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xB0); if (p) { func_0889A9B0(p); r = p; } D_08A28D68 = r; } return D_08A28D68 != 0; }

