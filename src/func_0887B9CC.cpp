/* 0x0887B9CC — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; char p[0x50 - 0x48]; char a[0x60]; char b[4]; };
extern "C" char D_08A2C6D8[1];
extern "C" void *D_08A289C4;
extern "C" void func_0887BC34(struct T *);
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0887B9CC(struct T *t, int f){ if (t) { t->vt = D_08A2C6D8; func_0887BC34(t); D_08A289C4 = 0; func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }

