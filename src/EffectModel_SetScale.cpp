struct T { char pad[0x10]; float x, y, z; };
struct S { int a; struct T *t; };
extern "C" void EffectModel_SetScale(struct S *s, float x, float y, float z){ struct T *t = s->t; t->x = x; t->y = y; t->z = z; }
