/* 0x08813004 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0]; void *vt; };
extern "C" char D_08A2D488[1];
extern "C" void func_088E1B34(void *);
extern "C" void func_08813004(struct T *t, int f){ if (t) { t->vt = D_08A2D488; if (f & 1) func_088E1B34(t); } }
