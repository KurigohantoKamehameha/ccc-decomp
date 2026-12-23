#include "game/actor.h"

extern "C" void func_08810700(void *, void *, struct Actor *, int, float);
extern "C" void func_08808EB4(struct Actor *s){ s->resource.shapeMotion = &s->motion.vtable; func_08810700(&s->motion.vtable, &s->resource.flags, s, s->id, 3.0f); }
