/* 0x08894244 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x1]; };
extern "C" struct T *D_08A28C80;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08894708(struct T *);
extern "C" bool func_08894244(void){ if (!D_08A28C80) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x1); if (p) { func_08894708(p); r = p; } D_08A28C80 = r; } return D_08A28C80 != 0; }

