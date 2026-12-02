/* 0x088971D0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2C928[1];
extern "C" void func_089A27D8(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_088971D0(struct T *t, int f){ if (t) { t->vt = D_08A2C928; func_089A27D8(t->b, 2); func_088B6764(t->a, 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }

