/* 0x0882BE60 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C4E8[1];
extern "C" void func_0882C17C(void *);
extern "C" void func_088F2AD0(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0882BE60(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C4E8; func_0882C17C(t); func_088F2AD0(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
