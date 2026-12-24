#include "game/actor_flag_groups.h"
#include "game/save.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
extern unsigned char Event_IsActive(void);

void Proc_UpdateAnimations(void)
{
    if (!CharaRes_AllReady())
        return;
    int i;
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->hidden)
                continue;
            if (!(g_GameState.flags & GAME_DUNGEON)) {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED))
                    continue;
            }
            if (actor->flags & ACTOR_PLAYING_FIXED_MOTION)
                continue;
            Actor_UpdateScript(actor);
            Actor_UpdateBusyState(actor);
            if (actor->flags & ACTOR_RERUN_SCRIPT) {
                Actor_UpdateScript(actor);
                actor->flags &= ~ACTOR_RERUN_SCRIPT;
            }
        }
    }
}
}
