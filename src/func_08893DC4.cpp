/* 0x08893DC4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C898[1];
extern "C" void func_0880555C(void *);
extern "C" void func_0880559C(void *, int);
extern "C" void func_08805648(void *);
extern "C" void func_088B6764(void *, int);
extern "C" void func_088B69F4(void *);
extern "C" void func_088E46E4(int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08893DC4(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C898; func_08805648(((char *)t + 0xB8)); func_088B69F4(((char *)t + 0x50)); func_0880555C(((char *)t + 0xB0)); func_088E46E4(0x4E); func_0880559C(((char *)t + 0xB8), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
