#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
extern Actor g_ActorMgr[4];
extern void *g_Camera;
extern int CharaRes_AllReady(void);
extern void GameCamera_SmoothYaw(void *);
extern int Event_IsActive(void);
extern void Actor_UpdatePathFollow(Actor *), Actor_UpdateMovement(Actor *), Actor_UpdateFade(Actor *),
    Actor_UpdateFace(Actor *), Actor_UpdateTint(Actor *), Actor_UpdateOverlay(Actor *), Actor_UpdateSteering(Actor *);

void Proc_UpdatePositions(void)
{
    int i;
    ActorLink *n;
    if (CharaRes_AllReady()) {
        GameCamera_SmoothYaw(g_Camera);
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
