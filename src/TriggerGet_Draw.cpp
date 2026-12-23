#include "game/trigger_get.h"

struct B { int x; void *p; };

extern "C" void Mob_Draw(void *, float, float, int);
extern "C" void TriggerGet_Draw(struct TriggerGet *s){ if (s->state == 10) Mob_Draw(((struct B *)s->mob)->p, 0.0f, 0.0f, 0); }
