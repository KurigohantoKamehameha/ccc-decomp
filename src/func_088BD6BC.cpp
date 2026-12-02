/* 0x088BD6BC — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2CBF0[1];
extern "C" void *D_08A293E0;
extern "C" void func_088BD868(struct T *);
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_088BD6BC(struct T *t, int f){ if (t) { t->vt = D_08A2CBF0; func_088BD868(t); D_08A293E0 = 0; func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }

