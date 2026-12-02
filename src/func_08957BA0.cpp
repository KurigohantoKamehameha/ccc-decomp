/* 0x08957BA0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x4C]; };
extern "C" struct T *D_08A2B530;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08957E94(struct T *);
extern "C" bool func_08957BA0(void){ if (!D_08A2B530) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x4C); if (p) { func_08957E94(p); r = p; } D_08A2B530 = r; } return D_08A2B530 != 0; }

