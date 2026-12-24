#include "game/funcs.h"
#include "game/protos.h"
#include "game/hidden_request.h"
#include "game/actor_funcs.h"

extern "C" {
extern HiddenRequestLink g_HiddenRequests;

void ActorMgr_RequestHidden(Actor *actor, int hidden, int othersOnly)
{
    HiddenRequest *request = (HiddenRequest *)Mem_New(sizeof(HiddenRequest));
    request->actor = actor;
    request->hidden = hidden;
    request->othersOnly = othersOnly;
    HiddenRequestLink *node = &request->node;
    DList_Init(node);
    request->node.request = request;
    DList_InsertBefore(&g_HiddenRequests, node);
}
}
