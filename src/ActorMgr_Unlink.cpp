#include "game/actor.h"

extern "C" void DList_Remove(ActorLink *);

extern "C" void ActorMgr_Unlink(Actor *actor)
{
    if (!(actor->flags & ACTOR_UNLINKED)) {
        DList_Remove(&actor->node);
        actor->flags |= ACTOR_UNLINKED;
    }
}
