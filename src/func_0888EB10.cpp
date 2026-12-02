/* 0x0888EB10 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C828[1];
extern "C" void func_088B6764(void *, int);
extern "C" void func_088B69F4(void *);
extern "C" void func_088E46E4(int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_089A1B70(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0888EB10(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C828; func_088B69F4(((char *)t + 0x50)); func_088E46E4(0x22); func_089A1B70(((char *)t + 0xB0), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
