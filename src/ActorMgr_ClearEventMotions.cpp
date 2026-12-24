#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"

extern "C" {
void ActorMgr_ClearEventMotions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *n;
        for (n = head->next; n != head; n = n->next) {
            Actor *actor = n->actor;
            if (actor) {
                if (!(actor->assetFlags & ACTOR_ASSET_KEEP_EVENT_MOTION)) {
                    actor->model.motion = 0;
                    actor->model.nextMotion = 0;
                } else
                    actor->assetFlags &= ~ACTOR_ASSET_KEEP_EVENT_MOTION;
            }
        }
    }
}
}
