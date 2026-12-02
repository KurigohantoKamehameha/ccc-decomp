/* 0x088BDCB8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; char p[0xA0 - 0x98]; char a[0xB0]; char b[4]; };
extern "C" char D_08A2CC20[1];
extern "C" void func_0889C9E0(void *, int);
extern "C" void func_0888CD84(void *, int);
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_088BDCB8(struct T *t, int f){ if (t) { t->vt = D_08A2CC20; func_0889C9E0(t->b, 2); func_0888CD84(t->a, 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }

