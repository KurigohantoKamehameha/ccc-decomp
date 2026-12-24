#include "game/actor_funcs.h"

void Actor_StartOverlay(Actor *actor, int a, int overlayMode, int overlayFrom, int overlayTo)
{
    actor->overlayState = 1;
    actor->overlayMode = overlayMode;
    actor->overlayFrom = overlayFrom;
    actor->overlayTo = overlayTo;
    actor->overlayTime = 0.0f;
    actor->overlayLength = (float)a;
}
