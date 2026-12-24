#include "game/actor.h"

extern "C" {
void Actor_UpdateBusyState(Actor *);
int Actor_GetRuleAction(Actor *);
int Actor_GetMoveAction(Actor *);

int Actor_ChooseAction(Actor *actor)
{
    int action;

    if (!(actor->flags & 0x100000))
        Actor_UpdateBusyState(actor);
    action = Actor_GetRuleAction(actor);
    if (action != -1)
        return action;
    action = Actor_GetMoveAction(actor);
    if (action != -1)
        return action;
    return -1;
}
}
