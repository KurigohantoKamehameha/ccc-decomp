#include "game/actor_funcs.h"
#include "game/design_parts.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/actor_actions.h"

extern "C" {
extern unsigned char Event_IsActive(void);
extern unsigned FieldStatus_GetFlags(void);
extern DesignMarker *FieldTrigger_GetCurrentAndScript(int);

int Actor_GetRuleAction(Actor *actor)
{
    int action = ACTION_NONE;
    if (!(actor->stateFlags & ACTOR_STATE_FREE) || Event_IsActive() || (actor->flags & 0x8000400) ||
        !(g_GameState.flags & GAME_DUNGEON) || (actor->flags & (ACTOR_HAS_PRIMARY_ACTION | ACTOR_HAS_SECONDARY_ACTION)))
        return ACTION_NONE;

    if (!(actor->options & 0x40)) {
        if (!actor->kind) {
            if (!(FieldStatus_GetFlags() & 0x1C0))
                return ACTION_NONE;
            DesignMarker *trigger = FieldTrigger_GetCurrentAndScript(0);
            if (trigger && (trigger->flags & 2))
                return ACTION_NONE;
        }
        if ((actor->options & 0x20) || (actor->stateFlags & 4))
            action = Actor_MatchRules(actor, actor->altRules);
        else
            action = Actor_MatchRules(actor, actor->rules);
    }
    if (action != ACTION_NONE)
        actor->stateFlags |= ACTOR_STATE_BUSY;
    return action;
}
}
