#include "game/actor.h"
#include "game/save.h"

typedef struct {
    char pad00[0x2C];
    unsigned flags;
} ActionInfo;

extern unsigned char Event_IsActive(void);
extern unsigned FieldStatus_GetFlags(void);
extern ActionInfo *FieldTrigger_GetCurrentAndScript(int);
extern int Actor_MatchRules(Actor *, void *);

int Actor_GetRuleAction(Actor *actor)
{
    int action = -1;
    if (!(actor->stateFlags & 1) || Event_IsActive() ||
        (actor->flags & 0x8000400) || !(g_GameState.flags & 0x40) ||
        (actor->flags & 0x202)) return -1;

    if (!(actor->options & 0x40)) {
        if (!actor->kind) {
            if (!(FieldStatus_GetFlags() & 0x1C0)) return -1;
            ActionInfo *info = FieldTrigger_GetCurrentAndScript(0);
            if (info && (info->flags & 2)) return -1;
        }
        if ((actor->options & 0x20) || (actor->stateFlags & 4))
            action = Actor_MatchRules(actor, actor->altRules);
        else
            action = Actor_MatchRules(actor, actor->rules);
    }
    if (action != -1) actor->stateFlags |= 2;
    return action;
}
