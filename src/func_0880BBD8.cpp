#include "game/actor.h"

extern "C" int FieldEffect_Delete(int);
extern "C" void func_0880BBD8(Actor* p0){ if (p0->fx == 0) { return; } FieldEffect_Delete(p0->fx); p0->fx = 0; return; }
