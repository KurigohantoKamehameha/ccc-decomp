/* 0x088949A0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C8F8[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_0888CD84(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_08988760(void *, int, int, void *, int, int);
extern "C" void func_089A2538(void *, int);
extern "C" void func_088B94F8(void);
extern "C" void func_088E1B34(void *);
extern "C" void func_088949A0(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C8F8; func_089A2538(((char *)t + 0x85C), 2); func_0880559C(((char *)t + 0x850), 2); func_0888CD84(((char *)t + 0x7F0), 2); func_08988760(((char *)t + 0x750), 2, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x430), 0xA, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x110), 0xA, 0x50, func_088B94F8, 0, 0); func_088B6764(((char *)t + 0xB0), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
