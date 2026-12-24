#include "game/actor_funcs.h"

extern "C" {
void DList_Remove(void *node);
}

void ActorMgr_Remove(Actor *actor)
{
    ActorMgr_Unlink(actor);
    DList_Remove(&actor->link);
}
