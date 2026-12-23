#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int Actor_ReleaseLookAt(Actor* p0){ int r0 = LookAt_Release(((char*)p0 + 1584)); p0->resource.shapeMotion = 0; return r0; }
