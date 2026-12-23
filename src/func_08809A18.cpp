#include "game/actor.h"

extern "C" int func_088FCFEC(void*);
extern "C" int func_08809A18(Actor* p0, float x0){ p0->scale.x = x0; int r0 = func_088FCFEC(((char*)p0 + 1008)); return r0; }
