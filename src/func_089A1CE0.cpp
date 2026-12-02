/* 0x089A1CE0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x8]; void *f8; };
extern "C" char D_08A2C888[1];
extern "C" void func_089A1E98(void *);
extern "C" void func_088E1B34(void *);
extern "C" void func_089A1CE0(struct T *t, int f){ if (t) { t->f8 = (void *)D_08A2C888; func_089A1E98(t); if (f & 1) func_088E1B34(t); } }
