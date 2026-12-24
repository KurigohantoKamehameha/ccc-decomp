#include "game/hidden_request.h"
#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/actor_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void ActorMgr_ClearHiddenRequests(void)
{
    HiddenRequestLink *link = g_HiddenRequests.next;
    while (link != &g_HiddenRequests) {
        HiddenRequest *request = link->request;
        HiddenRequestLink *next = request->node.next;
        DList_Remove((DListNode *)&request->node);
        Mem_Free(request);
        link = next;
    }
}
#ifdef __cplusplus
}
#endif
