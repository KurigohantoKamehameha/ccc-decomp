#include "game/actor.h"

extern "C" void Actor_HaltMove(Actor* p0){ p0->moving = 0; p0->moveTime = 0.0f; p0->fA80 = (p0->fA80 & -4); }
