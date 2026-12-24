#include "game/actor.h"

extern "C" void Actor_StartOverlay(struct Actor *actor, int a, int b, int c, int d)
{
    actor->overlayState = 1;
    actor->overlayMode = b;
    actor->overlayFrom = c;
    actor->overlayTo = d;
    actor->overlayTime = 0.0f;
    actor->overlayLength = (float)a;
}
