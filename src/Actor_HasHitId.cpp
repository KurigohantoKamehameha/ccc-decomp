#include "game/actor.h"

extern "C" int Actor_HasHitId(struct Actor *s, int v){ for (int i = 0; i < 16; i++) if (s->hitIds[i] == v) return 1; return 0; }
