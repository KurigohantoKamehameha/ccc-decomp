#include "game/actor.h"
#include "game/script.h"
typedef struct Node { Actor *actor; struct Node *next, *prev; } Node;
typedef struct { Node head; char gap[0x1C04]; } Group;
typedef struct { char pad[0x910]; Group groups[4]; } Manager;
extern Manager g_ActorMgr;
int Actor_GetReactionAction(Actor *); int Actor_GetForcedAction(Actor *); void ScriptContext_SetActor(Actor *); void Actor_ApplyAction(Actor *);  void Actor_UpdateSteering(Actor *);
void ActorMgr_UpdateReactions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        Node *h = &g_ActorMgr.groups[i].head;
        Node *n = h->next;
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
