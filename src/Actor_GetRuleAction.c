#include "game/actor.h"
#include "game/design_parts.h"
#include "game/save.h"

extern unsigned char Event_IsActive(void);
extern unsigned FieldStatus_GetFlags(void);
extern DesignMarker *FieldTrigger_GetCurrentAndScript(int);
extern int Actor_MatchRules(Actor *, ActorRule *);

int Actor_GetRuleAction(Actor *actor)
{
    int action = -1;
    if (!(actor->stateFlags & ACTOR_STATE_FREE) || Event_IsActive() ||
        (actor->flags & 0x8000400) || !(g_GameState.flags & 0x40) ||
        (actor->flags & (ACTOR_HAS_PRIMARY_ACTION | ACTOR_HAS_SECONDARY_ACTION))) return -1;

    if (!(actor->options & 0x40)) {
        if (!actor->kind) {
            if (!(FieldStatus_GetFlags() & 0x1C0)) return -1;
            DesignMarker *trigger = FieldTrigger_GetCurrentAndScript(0);
            if (trigger && (trigger->flags & 2)) return -1;
        }
        if ((actor->options & 0x20) || (actor->stateFlags & 4))
            action = Actor_MatchRules(actor, actor->altRules);
        else
            action = Actor_MatchRules(actor, actor->rules);
    }
    if (action != -1) actor->stateFlags |= ACTOR_STATE_BUSY;
    return action;
}
