/* 0x088B4D28 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CB78[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_088B54F0(void *);
extern "C" void func_0890F004(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_088B4D28(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CB78; func_088B54F0(t); func_0880559C(((char *)t + 0x68), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
