#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/actor_actions.h"
#include "game/script_funcs.h"

extern "C" {
int Actor_ApplyAction(Actor *actor)
{
    if (actor->flags & ACTOR_HAS_PRIMARY_ACTION) {
        actor->action = actor->primaryAction;
        actor->currentAction = ACTION_NONE;
        actor->flags &= ~(ACTOR_HAS_PRIMARY_ACTION | ACTOR_HAS_SECONDARY_ACTION);
        actor->stateFlags |= ACTOR_STATE_BUSY;
        actor->stateFlags &= ~ACTOR_STATE_FREE;
    } else if (actor->flags & ACTOR_HAS_SECONDARY_ACTION) {
        actor->action = actor->secondaryAction;
        actor->currentAction = ACTION_NONE;
        actor->flags &= ~ACTOR_HAS_SECONDARY_ACTION;
        actor->stateFlags |= ACTOR_STATE_BUSY;
        actor->stateFlags &= ~ACTOR_STATE_FREE;
    }
    if (actor->action != actor->currentAction) {
        actor->fCC = 0x1000000;
        actor->fD0 = -1;
        actor->currentAction = actor->action;
        actor->maxTurn = 35.0f;
        if (!(actor->stateFlags & ACTOR_STATE_CUSTOM_BLEND))
            actor->model.blendStep = 0.25f;
        actor->stateFlags &= ~0x20021010u;
        actor->actionFlags = 0;
        actor->motionSet->flags |= 4;
        Script_PrepareSub(&actor->script, actor->actions[actor->action]);
        Actor_SetSpeedFixed(actor, 0x100);
        return 1;
    }
    return 0;
}
}
