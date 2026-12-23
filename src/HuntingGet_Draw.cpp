#include "game/hunting_get.h"

struct B { int x; void *p; };

extern "C" void Mob_Draw(void *, float, float, int);
extern "C" void HuntingGet_Draw(struct HuntingGet *s){ if (s->f54 == 10) Mob_Draw(((struct B *)s->mob)->p, 0.0f, 0.0f, 0); }
