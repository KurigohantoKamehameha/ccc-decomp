/* 0x08897C38 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C958[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_089A2A34(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08897C38(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C958; func_089A2A34(((char *)t + 0x2FC), 2); func_0880559C(((char *)t + 0x2F0), 2); func_088B6764(((char *)t + 0x290), 2); func_088B6764(((char *)t + 0x230), 2); func_088B6764(((char *)t + 0x1D0), 2); func_088B6764(((char *)t + 0x170), 2); func_088B6764(((char *)t + 0x110), 2); func_088B6764(((char *)t + 0xB0), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
