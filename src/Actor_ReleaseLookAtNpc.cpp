#include "game/actor.h"

extern "C" int LookAt_Release(void*);
extern "C" int func_08810A1C(void*);
extern "C" int Actor_ReleaseLookAtNpc(Actor* p0){ LookAt_Release(((char*)p0 + 1584)); int r1 = func_08810A1C(((char*)p0 + 1584)); p0->resource.shapeMotion = 0; return r1; }
