/* 0x0884AA44 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x7C]; void *f7C; };
extern "C" char D_08A2C518[1];
extern "C" void func_0884AD98(void *);
extern "C" void func_0895BD80(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0884AA44(struct T *t, int f){ if (t) { t->f7C = (void *)D_08A2C518; func_0884AD98(t); func_0895BD80(((char *)t + 0xC), 2); if (f & 1) func_088E1B34(t); } }
