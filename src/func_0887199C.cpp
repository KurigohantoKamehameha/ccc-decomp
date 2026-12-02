/* 0x0887199C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xD0]; };
extern "C" struct T *D_08B64F70;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08871AF8(struct T *);
extern "C" bool func_0887199C(void){ if (!D_08B64F70) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xD0); if (p) { func_08871AF8(p); r = p; } D_08B64F70 = r; } return D_08B64F70 != 0; }
