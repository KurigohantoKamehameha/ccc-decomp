#include "game/actor.h"

void Actor_SpawnReappearEffect(Actor *);
void Actor_StartFade(Actor *, int, int, int);

void Actor_Reappear(Actor *actor)
{
    actor->secondLock = 90;
    Actor_StartFade(actor, 1, -1, 4);
    actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
    Actor_SpawnReappearEffect(actor);
    if (actor->partner && (actor->partner->stateFlags & (ACTOR_STATE_INVISIBLE | ACTOR_STATE_UNTARGETABLE))) {
        Actor_StartFade(actor, 1, -1, 4);
        actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
        Actor_SpawnReappearEffect(actor->partner);
    }
}
