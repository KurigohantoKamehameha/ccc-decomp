#include "game/actor.h"

extern "C" void Actor_UpdateOverlay(Actor *actor)
{
    if (actor->overlayState > 0) {
        float time = actor->overlayTime;
        if (time < actor->overlayLength) {
            actor->overlayTime = time + 1.0f;
            if (actor) {
            }
            return;
        }
        actor->overlayState = 2;
    }
}
