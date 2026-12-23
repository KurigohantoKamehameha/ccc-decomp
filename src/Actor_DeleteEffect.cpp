#include "game/actor.h"

extern "C" int FieldEffect_Delete(int);
extern "C" void Actor_DeleteEffect(Actor* p0){ if (p0->fx == 0) { return; } FieldEffect_Delete(p0->fx); p0->fx = 0; return; }
