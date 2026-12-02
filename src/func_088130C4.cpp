/* 0x088130C4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { void *f0; };
extern "C" char D_08A2C4D0[1];
extern "C" char D_08A2D460[1];
extern "C" void func_08813128(void *);
extern "C" void func_088E1B34(void *);
extern "C" void func_088130C4(struct T *t, int f){ if (t) { t->f0 = (void *)D_08A2C4D0; func_08813128(t); t->f0 = (void *)D_08A2D460; if (f & 1) func_088E1B34(t); } }
