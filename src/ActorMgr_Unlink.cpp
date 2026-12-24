#include "game/actor_funcs.h"

extern "C" void DList_Remove(ActorLink *);

void ActorMgr_Unlink(Actor *actor)
{
    if (!(actor->flags & ACTOR_UNLINKED)) {
        DList_Remove(&actor->node);
        actor->flags |= ACTOR_UNLINKED;
    }
}
