#include "game/actor.h"

#ifdef __cplusplus
extern "C" {
#endif
void Actor_UpdateBusyState(void *);
int Actor_GetRuleAction(void *);
int Actor_GetMoveAction(void *);

int Actor_ChooseAction(Actor *actor)
{
    int var_v0;

    if (!(actor->flags & 0x100000)) {
        Actor_UpdateBusyState(actor);
    }
    var_v0 = Actor_GetRuleAction(actor);
    if ((var_v0 != -1) || (var_v0 = Actor_GetMoveAction(actor), (var_v0 != -1))) {
        return var_v0;
    }
    return -1;
}

#ifdef __cplusplus
}
#endif
