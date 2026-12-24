#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"

void ActorMgr_Unlink(Actor *actor)
{
    if (!(actor->flags & ACTOR_UNLINKED)) {
        DList_Remove((DListNode *)&actor->node);
        actor->flags |= ACTOR_UNLINKED;
    }
}
