#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"

void ActorMgr_Remove(Actor *actor)
{
    ActorMgr_Unlink(actor);
    DList_Remove((DListNode *)&actor->link);
}
