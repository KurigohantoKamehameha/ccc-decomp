#include "game/actor_funcs.h"
#include "game/actor_actions.h"

extern "C" {
int Actor_ChooseAction(Actor *actor)
{
    int action;

    if (!(actor->flags & ACTOR_RERUN_SCRIPT))
        Actor_UpdateBusyState(actor);
    action = Actor_GetRuleAction(actor);
    if (action != ACTION_NONE)
        return action;
    action = Actor_GetMoveAction(actor);
    if (action != ACTION_NONE)
        return action;
    return ACTION_NONE;
}
}
