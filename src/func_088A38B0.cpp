/* 0x088A38B0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CA88[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_08988760(void *, int, int, void *, int, int);
extern "C" void func_089A3580(void *, int);
extern "C" void func_088B94F8(void);
extern "C" void func_088E1B34(void *);
extern "C" void func_088A38B0(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CA88; func_0880559C(((char *)t + 0x208), 2); func_089A3580(((char *)t + 0x1F0), 2); func_08988760(((char *)t + 0xB0), 4, 0x50, func_088B94F8, 0, 0); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
