/* 0x088A3A1C — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x50]; char m50[0x1A0]; char m100[0x10]; int st; };
extern "C" struct PMF D_089B9F38;
extern "C" void func_088B6B50(void *, int, int, int);
extern "C" void func_089A36D4(void *, int);
extern "C" int func_088B6C88(void *);
extern "C" void func_089A3694(void *, const struct PMF *, bool);
extern "C" void func_088A3A1C(struct S *s){ switch (s->st) { case 0: func_088B6B50(s->m50, 2, 1, 0); func_089A36D4(s->m100, 1); break; case 1: if (func_088B6C88(s->m50)) func_089A3694(s->m100, &D_089B9F38, false); break; } }

