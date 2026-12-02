/* 0x08810698 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { void *f0; };
extern "C" char D_08A2C4B0[1];
extern "C" char D_08A2D478[1];
extern "C" void func_0899FD74(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_08810698(struct T *t, int f){ if (t) { t->f0 = (void *)D_08A2C4B0; func_0899FD74(((char *)t + 0x284), 2); t->f0 = (void *)D_08A2D478; if (f & 1) func_088E1B34(t); } }
