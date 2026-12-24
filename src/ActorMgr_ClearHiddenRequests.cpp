#include "game/funcs.h"
#include "game/protos.h"
#include "game/hidden_request.h"
#include "game/actor_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern HiddenRequestLink g_HiddenRequests;

void ActorMgr_ClearHiddenRequests(void)
{
    HiddenRequestLink *link = g_HiddenRequests.next;
    while (link != &g_HiddenRequests) {
        HiddenRequest *request = link->request;
        HiddenRequestLink *next = request->node.next;
        DList_Remove(&request->node);
        Mem_Free(request);
        link = next;
    }
}
#ifdef __cplusplus
}
#endif
