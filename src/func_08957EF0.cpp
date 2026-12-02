/* 0x08957EF0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; };
extern "C" char D_08A2D310[1];
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08957EF0(struct T *t, int f){ if (t) { t->vt = D_08A2D310; func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }

