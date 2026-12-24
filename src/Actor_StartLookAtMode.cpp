#include "game/actor.h"

struct Q { int v[4]; };

extern "C" void Actor_GetHeadPos(Actor *, Q *); extern "C" int Actor_GetRotation(Actor *); extern "C" void LookAt_StartMode(void *, int, Q *, int);
extern "C" void Actor_StartLookAtMode(Actor *s, int b){ Q q; int *m = ((int *)&s->motion.vtable); Actor_GetHeadPos(s, &q); LookAt_StartMode(m, b, &q, Actor_GetRotation(s)); }
