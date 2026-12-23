struct B { int x; void *p; };
struct S { char pad[0x48]; struct B *b; char p2[8]; int st; };
extern "C" void func_088E4AC0(void *, float, float, int);
extern "C" void HuntingGet_Draw(struct S *s){ if (s->st == 10) func_088E4AC0(s->b->p, 0.0f, 0.0f, 0); }
