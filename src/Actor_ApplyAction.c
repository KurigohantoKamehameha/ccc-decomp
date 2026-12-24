#include "game/actor.h"
#include "game/funcs.h"
#include "game/script.h"
extern void Actor_SetSpeedFixed(Actor *, int);

int Actor_ApplyAction(Actor *actor)
{
    if (actor->flags & 2) {
        actor->action = actor->primaryAction;
        actor->currentAction = -1;
        actor->flags &= ~0x202u;
        actor->stateFlags |= 2;
        actor->stateFlags &= ~1u;
    } else if (actor->flags & 0x200) {
        actor->action = actor->secondaryAction;
        actor->currentAction = -1;
        actor->flags &= ~0x200u;
        actor->stateFlags |= 2;
        actor->stateFlags &= ~1u;
    }
    if (actor->action != actor->currentAction) {
        actor->fCC = 0x1000000;
        actor->fD0 = -1;
        actor->currentAction = actor->action;
        actor->maxTurn = 35.0f;
        if (!(actor->stateFlags & 0x20000000)) actor->model.blendStep = 0.25f;
        actor->stateFlags &= ~0x20021010u;
        actor->actionFlags = 0;
        *(unsigned int *)actor->motionSet |= 4;
        Script_PrepareSub(&actor->script, actor->actions[actor->action]);
        Actor_SetSpeedFixed(actor, 0x100);
        return 1;
    }
    return 0;
}
