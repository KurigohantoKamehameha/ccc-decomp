/* 0x088798E0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x50]; char m50[0xB0]; char m100[0x10]; int st; };
extern "C" struct PMF D_089B5398;
extern "C" void func_088B6B50(void *, int, int, int);
extern "C" void func_089A0CD8(void *, int);
extern "C" int func_088B6C88(void *);
extern "C" void func_089A0C98(void *, const struct PMF *, bool);
extern "C" void func_088798E0(struct S *s){ switch (s->st) { case 0: func_088B6B50(s->m50, 2, 1, 0); func_089A0CD8(s->m100, 1); break; case 1: if (func_088B6C88(s->m50)) func_089A0C98(s->m100, &D_089B5398, false); break; } }
