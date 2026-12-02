/* 0x088C9DE4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x320]; };
extern "C" struct T *D_08A294C8;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088C9EE8(struct T *);
extern "C" bool func_088C9DE4(void){ if (!D_08A294C8) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x320); if (p) { func_088C9EE8(p); r = p; } D_08A294C8 = r; } return D_08A294C8 != 0; }

