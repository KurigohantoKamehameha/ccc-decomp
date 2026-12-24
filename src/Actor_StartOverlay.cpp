#include "game/actor.h"

extern "C" void Actor_StartOverlay(struct Actor *actor, int a, int overlayMode, int overlayFrom, int overlayTo)
{
    actor->overlayState = 1;
    actor->overlayMode = overlayMode;
    actor->overlayFrom = overlayFrom;
    actor->overlayTo = overlayTo;
    actor->overlayTime = 0.0f;
    actor->overlayLength = (float)a;
}
