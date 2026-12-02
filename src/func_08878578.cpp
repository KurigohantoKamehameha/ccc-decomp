/* 0x08878578 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xE0]; };
extern "C" struct T *D_08B64F90;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088787B4(struct T *);
extern "C" bool func_08878578(void){ if (!D_08B64F90) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xE0); if (p) { func_088787B4(p); r = p; } D_08B64F90 = r; } return D_08B64F90 != 0; }

