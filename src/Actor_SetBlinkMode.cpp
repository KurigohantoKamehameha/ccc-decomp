#include "game/actor.h"

extern "C" void Actor_SetBlinkMode(Actor* p0, int p1){ p0->hiShape = -1; p0->hiMode = p1; p0->hiStep = 0; p0->hiWait = 0; p0->hiAgain = 0; p0->f900 = 0; }
