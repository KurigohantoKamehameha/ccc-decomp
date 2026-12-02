/* 0x089599BC — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char b[0x180]; };
extern "C" struct T *D_08A2B548;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08959E1C(struct T *);
extern "C" bool func_089599BC(void){ if (!D_08A2B548) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x180); if (p) { func_08959E1C(p); r = p; } D_08A2B548 = r; } return D_08A2B548 != 0; }

