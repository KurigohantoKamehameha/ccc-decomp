#include "game/actor.h"
#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
void ActorMgr_Unlink(Actor *actor)
{
    if (!(actor->flags & 0x20)) {
        DList_Remove(((void *)((signed char *)actor + 0x910)));
        actor->flags = (int) (actor->flags | 0x20);
    }
}

#ifdef __cplusplus
}
#endif
