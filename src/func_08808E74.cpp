#include "game/actor.h"

extern "C" int func_08810784(void*);
extern "C" int func_08810A1C(void*);
extern "C" int func_08808E74(Actor* p0){ func_08810784(((char*)p0 + 1584)); int r1 = func_08810A1C(((char*)p0 + 1584)); p0->resource.shapeMotion = 0; return r1; }
