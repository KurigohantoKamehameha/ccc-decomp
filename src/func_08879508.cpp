/* 0x08879508 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C678[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_0888CD84(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_088B94F8(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_089A0B84(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08879508(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C678; func_0880559C(((char *)t + 0x1C4), 2); func_0888CD84(((char *)t + 0x140), 2); func_089A0B84(((char *)t + 0x100), 2); func_088B94F8(((char *)t + 0xB0), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
