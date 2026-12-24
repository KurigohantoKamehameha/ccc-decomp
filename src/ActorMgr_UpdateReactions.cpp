#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

void ActorMgr_UpdateReactions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n = h->next;
        if (n != h) {
            do {
                Actor *actor = n->actor;
                int k = Actor_GetReactionAction(actor);
                if (k == -1)
                    k = Actor_GetForcedAction(actor);
                if (k != -1) {
                    actor->action = k;
                    ScriptContext_SetActor(actor);
                    Actor_ApplyAction(actor);
                    Script_Update((Script *)&actor->script, 1);
                    Actor_UpdateSteering(actor);
                }
                n = n->next;
            } while (n != h);
        }
    }
}
}
