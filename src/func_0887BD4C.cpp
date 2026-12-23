struct B { int x; void *p; };
struct S { char pad[0x48]; struct B *b; char p2[4]; int st; };
extern "C" void Mob_Draw(void *, float, float, int);
extern "C" void func_0887BD4C(struct S *s){ if (s->st == 10) Mob_Draw(s->b->p, 0.0f, 0.0f, 0); }
