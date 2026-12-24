#include "game/actor_funcs.h"

extern "C" {
extern int Area_AllowsAiRules(void);
extern void Chara_AddMp(Actor *, int);

int Actor_MatchRules(Actor *actor, ActorRule *rules)
{
    int result = -1;
    int cost = 0;
    if (!actor->kind) {
        Actor *partner = actor->partner;
        if (partner && ((partner->stateFlags & ACTOR_STATE_DISABLED) || (partner->flags & ACTOR_UNLINKED)))
            return -1;
        if (!Area_AllowsAiRules())
            return -1;
    }
    for (; rules->buttonSet != -1; rules++) {
        unsigned input;
        switch (rules->buttonSet) {
        case 0:
            input = actor->buttons[0];
            break;
        case 1:
            input = actor->buttons[1];
            break;
        case 2:
            input = actor->buttons[2];
            break;
        case 3:
            input = actor->buttons[3];
            break;
        case 4:
            input = actor->buttons[4];
            break;
        default:
            input = 0;
            break;
        }
        if (!(actor->buttons[0] & rules->heldButtons) && rules->heldButtons)
            continue;
        if (!(input & rules->buttons))
            continue;
        if ((actor->options & rules->requiredOptions) != rules->requiredOptions)
            continue;
        if (rules->needsFirstLockFree && actor->firstLock)
            continue;
        if (rules->needsSecondLockFree && actor->secondLock)
            continue;
        if (rules->costsMp && !Actor_CanPaySkillCost(actor, &cost))
            continue;
        if (rules->costsMp)
            Chara_AddMp(actor, (int)-(float)cost);
        result = rules->action;
    }
    return result;
}
}
