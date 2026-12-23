#include "game/actor.h"

extern "C" void LookAt_Init(void *, void *, struct Actor *, int, float);
extern "C" void Actor_InitLookAt(struct Actor *s){ s->resource.shapeMotion = &s->motion.vtable; LookAt_Init(&s->motion.vtable, &s->resource.flags, s, s->id, 3.0f); }
