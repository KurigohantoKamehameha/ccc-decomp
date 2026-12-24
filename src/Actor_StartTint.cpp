#include "game/actor.h"

extern "C" void Actor_StartTint(Actor* p0, int p1, int p2, int p3, int p4){ p0->tintMode = p1; p0->tintFrom = p2; p0->tintTo = p3; p0->tintLength = p4; p0->tintTime = 0; }
