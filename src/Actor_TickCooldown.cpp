#include "game/actor.h"

extern "C" void Actor_TickCooldown(Actor *actor)
{
    if (actor->cooldown <= 0) {
        return;
    }
    actor->cooldown = (actor->cooldown - 1);
    if (actor->cooldown > 0) {
        return;
    }
    actor->cooldown = 0;
}
