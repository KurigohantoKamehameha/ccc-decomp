#include "game/actor.h"

extern "C" void Actor_SetMotionBlend(Actor* p0, float x0){ p0->resource.blend = x0; p0->stateFlags = (p0->stateFlags | 0x20000000); }
