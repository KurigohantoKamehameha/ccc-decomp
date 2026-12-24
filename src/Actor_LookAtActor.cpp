#include "game/actor.h"

extern "C" int LookAt_SetActorTarget(void *, int);
extern "C" int Actor_LookAtActor(Actor *p0, int p1, int p2){ int r0 = LookAt_SetActorTarget(((char *)&p0->motion), p2); return r0; }
