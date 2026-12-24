#include "game/actor.h"

extern "C" void Actor_SetBlinkMode(Actor *actor, int hiMode)
{
    actor->hiShape = -1;
    actor->hiMode = hiMode;
    actor->hiStep = 0;
    actor->hiWait = 0;
    actor->hiAgain = 0;
    actor->blinkApplied = 0;
}
