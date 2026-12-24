#include "game/actor.h"

extern "C" void Actor_AddHitId(struct Actor *s, int v){ s->hitIds[s->hitIdCount] = v; s->hitIdCount++; if (s->hitIdCount == 16) s->hitIdCount = 0; }
