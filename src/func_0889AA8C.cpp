/* 0x0889AA8C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C9B8[1];
extern "C" void func_088B6764(void *, int);
extern "C" void func_088B69F4(void *);
extern "C" void func_088E46E4(int);
extern "C" void func_088E5754(int);
extern "C" void func_088F06EC(int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0889AA8C(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C9B8; func_088B69F4(((char *)t + 0x50)); func_088F06EC(0x146); func_088E5754(0x446); func_088E46E4(0x447); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
