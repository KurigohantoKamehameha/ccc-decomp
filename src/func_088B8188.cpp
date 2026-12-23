struct T { int x; void *p; };
struct S { struct T *t; };
extern "C" int Mob_GetPartPriority(void *, int);
extern "C" int func_088B8188(struct S *s, int i){ if (i < 0 || s->t == 0) return -1; return Mob_GetPartPriority(s->t->p, i); }
