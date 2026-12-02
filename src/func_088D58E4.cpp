/* 0x088D58E4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CFC0[1];
extern "C" void func_088D5CD0(void *);
extern "C" void func_0890F004(void *, void *);
extern "C" void func_088E1B34(void *);
extern "C" void func_088D58E4(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CFC0; func_088D5CD0(t); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
