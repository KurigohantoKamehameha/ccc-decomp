/* 0x0884E774 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C528[1];
extern "C" void func_0883C918(void);
extern "C" void func_0883FB18(void);
extern "C" void func_0884C7D8(void);
extern "C" void func_0884E9C0(void *);
extern "C" void func_0890F004(void *, void *);
extern "C" void func_088E1B34(void *);
extern "C" void func_0884E774(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C528; func_0884E9C0(t); func_0883C918(); func_0883FB18(); func_0884C7D8(); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
