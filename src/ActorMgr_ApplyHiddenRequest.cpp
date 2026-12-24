#include "game/hidden_request.h"
#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
extern HiddenRequestLink g_HiddenRequests;
extern Actor g_ActorMgr[4];

void ActorMgr_ApplyHiddenRequest(void)
{
    Actor *companion = 0;
    ActorLink *n = (ActorLink *)g_HiddenRequests.next;
    if (n != (ActorLink *)&g_HiddenRequests) {
        HiddenRequest *request = (HiddenRequest *)n->actor;
        if (request->othersOnly == 1) {
            Actor *actor = request->actor;
            if (actor) {
                Actor *other = actor->partner;
                if (other)
                    companion = other;
                else {
                    other = actor->leader;
                    if (other)
                        companion = other;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (n = head->next; n != head; n = n->next) {
                Actor *actor = n->actor;
                if (request->othersOnly == 0 || (actor != request->actor && actor != companion)) {
                    if (!(actor->flags & ACTOR_DEFEATED))
                        actor->nextHidden = request->hidden;
                }
            }
        }
        DList_Remove((DListNode *)&request->node);
        Mem_Free(request);
    }
}
}
