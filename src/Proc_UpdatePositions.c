#include "game/save.h"
#include "game/actor.h"
typedef struct Node { Actor *actor; struct Node *next; } Node;
typedef struct { char p[0x910]; Node head; char q[0x12F8]; } Group;
extern Group g_ActorMgr[4];
extern void *g_Camera;
extern int CharaRes_AllReady(void);
extern void GameCamera_SmoothYaw(void *);
extern int Event_IsActive(void);
extern void Actor_UpdatePathFollow(Actor *), Actor_UpdateMovement(Actor *), Actor_UpdateFade(Actor *), Actor_UpdateFace(Actor *), Actor_UpdateTint(Actor *), Actor_UpdateOverlay(Actor *), Actor_UpdateSteering(Actor *);
void Proc_UpdatePositions(void)
{
    int i;
    Node *n;
    if (CharaRes_AllReady()) {
        GameCamera_SmoothYaw(g_Camera);
        for (i = 0; i < 4; i++) {
            Node *head = &g_ActorMgr[i].head;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (a->stateFlags & 0x4000)
                    continue;
                if (a->hidden)
                    continue;
                if (!(g_GameState.flags & 0x40)) {
                    if (!(a->flags & 0x1000) && (a->flags & 4) && !Event_IsActive())
                        continue;
                } else {
                    if (!(a->flags & 0x1000) && (a->flags & 4))
                        continue;
                }
                Actor_UpdatePathFollow(a);
                Actor_UpdateMovement(a);
                Actor_UpdateFade(a);
                Actor_UpdateFace(a);
                Actor_UpdateTint(a);
                Actor_UpdateOverlay(a);
                if (!(a->flags & 8))
                    Actor_UpdateSteering(a);
            }
        }
    }
}
