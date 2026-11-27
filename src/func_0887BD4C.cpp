/* 0x0887BD4C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct B { int x; void *p; };
struct S { char pad[0x48]; struct B *b; char p2[4]; int st; };
extern "C" void func_088E4AC0(void *, float, float, int);
extern "C" void func_0887BD4C(struct S *s){ if (s->st == 10) func_088E4AC0(s->b->p, 0.0f, 0.0f, 0); }
