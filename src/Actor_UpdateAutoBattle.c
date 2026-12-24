#include "game/actor.h"

extern void Actor_SetAction(Actor *, int, int);

void Actor_UpdateAutoBattle(Actor *actor)
{
    unsigned int flags = actor->flags;
    if (!(flags & 0x80000000u))
        return;

    unsigned int lifetime = actor->timer;
    if (lifetime == 0)
        return;
    --lifetime;
    actor->timer = lifetime;
    if (lifetime != 0)
        return;

    unsigned int clear = 0x7FFFFFFFu;
    actor->flags = flags & clear;
    ++actor->autoWinCount;
    if (actor->partner)
        actor->partner->flags &= clear;

    actor->targetActor->flags &= clear;
    actor->targetActor->flags |= ACTOR_DEFEATED;
    Actor_SetAction(actor->targetActor, 0x11, 0);
    actor->targetActor = 0;
    --actor->autoBattleTimer;
}
