/* 0x08967F38 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2D3A0[1];
extern "C" void func_0890F004(void *, int);
extern "C" void func_0893A76C(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08967F38(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2D3A0; func_0893A76C(((char *)t + 0x80), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
