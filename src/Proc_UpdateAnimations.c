#include "game/actor_flag_groups.h"
#include "game/save.h"
#include "game/funcs.h"
#include "game/protos.h"

extern unsigned char Event_IsActive(void);
extern void Actor_UpdateBusyState(void *);

void Proc_UpdateAnimations(void)
{
    if (!CharaRes_AllReady()) return;
    int i;
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & 0x4000) continue;
            if (actor->hidden) continue;
            if (!(g_GameState.flags & 0x40)) {
                if (!(actor->flags & 0x1000) && (actor->flags & 4) && !Event_IsActive()) continue;
            } else {
                if (!(actor->flags & 0x1000) && (actor->flags & 4)) continue;
            }
            if (actor->flags & 8) continue;
            Actor_UpdateScript(actor);
            Actor_UpdateBusyState(actor);
            if (actor->flags & 0x100000) {
                Actor_UpdateScript(actor);
                actor->flags &= ~0x100000u;
            }
        }
    }
}
