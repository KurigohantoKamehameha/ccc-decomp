/* 0x088AFF14 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0xFC0]; };
struct P2 { int a, b; };
extern "C" struct T *D_08A290D0;
extern "C" struct P2 D_08B655B8;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088B0304(struct T *);
extern "C" bool func_088AFF14(void){ if (!D_08A290D0) { D_08B655B8.a = 0; D_08B655B8.b = 0; struct T *r = 0; struct T *p = (struct T *)func_088E1994(0xFC0); if (p) { func_088B0304(p); r = p; } D_08A290D0 = r; } return D_08A290D0 != 0; }
