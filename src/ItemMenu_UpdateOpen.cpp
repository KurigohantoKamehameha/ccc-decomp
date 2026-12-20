struct PMF { short d; short i; void *f; };
struct S { char pad[0x50]; char m50[(0xB0) + 2444]; char m100[0x10]; int st; };
extern "C" struct PMF D_089B73C0;
extern "C" void Layout_PlayMotion(void *, int, int, int);
extern "C" void func_089A15AC(void *, int);
extern "C" int Layout_IsMotionEnd(void *);
extern "C" void func_089A156C(void *, const struct PMF *, bool);
extern "C" void ItemMenu_UpdateOpen(struct S *s){ switch (s->st) { case 0: Layout_PlayMotion(s->m50, 1, 1, 0); func_089A15AC(s->m100, 1); break; case 1: if (Layout_IsMotionEnd(s->m50)) func_089A156C(s->m100, &D_089B73C0, false); break; } }
