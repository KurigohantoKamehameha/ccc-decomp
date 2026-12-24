#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/chara_res_funcs.h"
#include "game/event_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/proc_funcs.h"
#include "game/camera_globals.h"
#include "game/actor_flag_groups.h"

extern "C" {

void Proc_UpdatePositions(void)
{
    int i;
    ActorLink *n;
    if (CharaRes_AllReady()) {
        GameCamera_SmoothYaw((GameCamera *)g_Camera);
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (a->stateFlags & ACTOR_STATE_DISABLED)
                    continue;
                if (a->hidden)
                    continue;
                if (!(g_GameState.flags & GAME_DUNGEON)) {
                    if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED) && !Event_IsActive())
                        continue;
                } else {
                    if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED))
                        continue;
                }
                Actor_UpdatePathFollow(a);
                Actor_UpdateMovement(a);
                Actor_UpdateFade(a);
                Actor_UpdateFace(a);
                Actor_UpdateTint(a);
                Actor_UpdateOverlay(a);
                if (!(a->flags & ACTOR_PLAYING_FIXED_MOTION))
                    Actor_UpdateSteering(a);
            }
        }
    }
}
}
