#include "game/actor.h"
#include "game/script.h"
extern Actor g_ActorMgr[4];
int Actor_GetReactionAction(Actor *); int Actor_GetForcedAction(Actor *); void ScriptContext_SetActor(Actor *); void Actor_ApplyAction(Actor *);  void Actor_UpdateSteering(Actor *);
void ActorMgr_UpdateReactions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        ActorLink *n = h->next;
        if (n != h) {
            do {
                Actor *a = n->actor;
                int k = Actor_GetReactionAction(a);
                if (k == -1) k = Actor_GetForcedAction(a);
                if (k != -1) {
                    a->action = k;
                    ScriptContext_SetActor(a);
                    Actor_ApplyAction(a);
                    Script_Update((Script *)&a->script, 1);
                    Actor_UpdateSteering(a);
                }
                n = n->next;
            } while (n != h);
        }
    }
}
