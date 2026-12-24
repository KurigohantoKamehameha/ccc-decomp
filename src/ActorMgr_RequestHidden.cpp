#include "game/hidden_request.h"
#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
extern HiddenRequestLink g_HiddenRequests;

void ActorMgr_RequestHidden(Actor *actor, int hidden, int othersOnly)
{
    HiddenRequest *request = (HiddenRequest *)Mem_New(sizeof(HiddenRequest));
    request->actor = actor;
    request->hidden = hidden;
    request->othersOnly = othersOnly;
    HiddenRequestLink *node = &request->node;
    DList_Init((DListNode *)node);
    request->node.request = request;
    DList_InsertBefore((DListNode *)&g_HiddenRequests, (DListNode *)node);
}
}
