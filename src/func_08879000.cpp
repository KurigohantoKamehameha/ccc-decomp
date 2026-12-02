/* 0x08879000 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x1E0]; };
extern "C" struct T *D_08B64F94;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_0887944C(struct T *);
extern "C" bool func_08879000(void){ if (!D_08B64F94) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x1E0); if (p) { func_0887944C(p); r = p; } D_08B64F94 = r; } return D_08B64F94 != 0; }

