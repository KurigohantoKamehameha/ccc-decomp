/* 0x088A4AA4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x210]; };
extern "C" struct T *D_08B65588;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088A4CC4(struct T *);
extern "C" bool func_088A4AA4(void){ if (!D_08B65588) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x210); if (p) { func_088A4CC4(p); r = p; } D_08B65588 = r; } return D_08B65588 != 0; }

