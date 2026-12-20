struct PMF { short d; short i; void *f; };
struct S { char pad[0x50]; char m50[0x1A0]; char m100[0x10]; int st; };
extern "C" struct PMF D_089B9F38;
extern "C" void Layout_PlayMotion(void *, int, int, int);
extern "C" void func_089A36D4(void *, int);
extern "C" int Layout_IsMotionEnd(void *);
extern "C" void func_089A3694(void *, const struct PMF *, bool);
extern "C" void func_088A3A1C(struct S *s){ switch (s->st) { case 0: Layout_PlayMotion(s->m50, 2, 1, 0); func_089A36D4(s->m100, 1); break; case 1: if (Layout_IsMotionEnd(s->m50)) func_089A3694(s->m100, &D_089B9F38, false); break; } }
