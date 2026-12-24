#include "game/actor.h"

extern "C" void Actor_AddHitId(struct Actor *s, int v){ s->f88[s->fC8] = v; s->fC8++; if (s->fC8 == 16) s->fC8 = 0; }
