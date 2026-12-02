/* 0x089A3244 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0xC]; void *fC; };
extern "C" char D_08A2CA48[1];
extern "C" void func_089A32F8(void *);
extern "C" void func_088E1B34(void *);
extern "C" void func_089A3244(struct T *t, int f){ if (t) { t->fC = (void *)D_08A2CA48; func_089A32F8(t); if (f & 1) func_088E1B34(t); } }
