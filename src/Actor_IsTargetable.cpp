#include "game/actor_funcs.h"
#include "game/chara_id_funcs.h"

extern "C" {
int Actor_IsTargetable(Actor *actor, int ignoreAttack)
{
    if (actor->flags & (ACTOR_IN_AUTO_BATTLE | ACTOR_DEFEATED))
        return 0;
    if (!(actor->stateFlags & 0x4000000) || !ignoreAttack) {
        if (actor->actionFlags & 1)
            return 0;
        if (actor->stateFlags & 0x200)
            return 0;
    }
    if (!(actor->stateFlags & ACTOR_STATE_UNTARGETABLE) && !CharaId_IsNpc(actor->id) && !actor->blinkTime) {
        return 1;
    }
    return 0;
}
}
