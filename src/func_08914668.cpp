/* 0x08914668 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; void *f48; void *f4C; };
extern "C" char D_08A2D138[1];
extern "C" void func_0890F004(void *, void *);
extern "C" int D_08A29B10;
extern "C" void func_088E1B34(void *);
extern "C" void func_08914668(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2D138; D_08A29B10 = 0; t->f48 = (void *)0; t->f4C = (void *)0; func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
