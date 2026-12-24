#include "game/actor_funcs.h"

void Actor_TickCooldown(Actor *actor)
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
