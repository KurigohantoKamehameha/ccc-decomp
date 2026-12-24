#include "game/actor.h"
#include "game/save.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"

extern "C" GameCamera *g_Camera;
struct V4 { float x, y, z, r; } __attribute__((aligned(16)));
struct Actor; extern "C" Actor *Actor_FindNearestTarget(Actor *, float, int);

extern "C" { extern Actor g_ActorMgr[4]; int CharaRes_AllReady(void); void ActorMgr_ApplyHiddenRequest(void); void Actor_UpdateAutoBattle(Actor *); void Actor_UpdateRespawn(Actor *); int Event_IsActive(void); void Actor_DeleteEffect(Actor *); void ActorMgr_Unlink(Actor *); Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3A *); Actor *Actor_FindNearestTarget(Actor *, float, int); int Field_GetFlags(void); void Model_GetBoundSphere(int *, V4 *, float *); int Camera_TestSphere(int *, V4 *, float); void Actor_UpdateButtons(Actor *); }
extern "C" void Proc_UpdateInput(void)
{
    ActorLink *h;
    ActorLink *n;
    int i;
    if (!CharaRes_AllReady())
        return;
    ActorMgr_ApplyHiddenRequest();
    if (!g_GameState.pauseMode)
    {
        for (i = 0; i <= 3; i++)
        {
            ActorLink *h = &(g_ActorMgr + i)->link;
            for (n = h->next; n != h; n = n->next)
            {
                Actor *a = n->actor;
                if (!a->nextHidden && !a->hidden)
                {
                    Actor_UpdateAutoBattle(a);
                    Actor_UpdateRespawn(a);
                }
            }
        }
    }
    for (i = 0; i <= 3; i++)
    {
        ActorLink *h = &g_ActorMgr[i].node;
        for (n = h->next; n != h;)
        {
            Actor *a = n->actor;
            n = n->next;
            if (ACTOR_STATE_DISABLED & a->stateFlags)
                continue;
            char go = 0;
            if ((a->flags & ACTOR_DESPAWN_WHEN_CULLED) && (a->respawnTime == 60 || Event_IsActive()))
                go = 1;
            if (a->flags & ACTOR_DESPAWN)
                go = 1;
            if (go)
            {
                Actor_DeleteEffect(a);
                a->respawnTime = a->respawnEvent;
                a->flags |= ACTOR_WAITING_RESPAWN;
                a->flags = a->flags & (~0x2000000);
                ActorMgr_Unlink(a);
            }
        }
    }
    Vec3A eye;
    Actor *who = Actor_FindByKind(g_Camera->actorKind);
    if (who)
        Actor_GetPos(who, &eye);
    else
    {
        Vec3A t;
        Vec3A *pt = &t;
        t.x = g_Camera->target.x;
        t.y = g_Camera->target.y;
        t.z = g_Camera->target.z;
        eye = t;
    }
    for (i = 0; i < 4; i++)
    {
        ActorLink *h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next)
        {
            Actor *a = n->actor;
            if (a->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (!a->group)
                a->nearestTarget = Actor_FindNearestTarget(a, 8.1f, 0);
            else
                a->nearestTarget = Actor_FindNearestTarget(a, 99999.9f, 0);
            int was = a->flags;
            a->flags &= ~ACTOR_CULLED;
            if (!g_GameState.pauseMode)
                a->flags &= ~0x400;
            if (a->nextHidden)
            {
                a->hidden = a->nextHidden;
                a->nextHidden = 0;
            }
            a->stateFlags &= ~ACTOR_STATE_JUST_VISIBLE;
            if (!(a->flags & ACTOR_DEFEATED) && !a->safeTime)
            {
                if (a->fadeStep == 5 && (!(0x800000 & Field_GetFlags()) || !Event_IsActive()))
                    a->flags |= ACTOR_CULLED;
                else
                    if (!(a->stateFlags & ACTOR_STATE_NO_CULLING))
                    {
                        int *zview = &(*(int *)&g_Camera->camera.dirty);
                        int vis = 1;
                        if ((*(int *)&g_GameState.flags) & 0x40)
                        {
                            Vec3A d;
                            Sub(d, eye, (*(Vec3A *)&a->position));
                            if (d.x * d.x + d.y * d.y + d.z * d.z < 36.0f || (a->aiFlags & 1))
                                vis = 0;
                        }
                        if (vis)
                        {
                            V4 s;
                            Model_GetBoundSphere((int *)&a->model.flags, &s, &s.r);
                            s.r *= a->settings->modelScale;
                            s.x *= a->settings->modelScale;
                            s.y *= a->settings->modelScale;
                            s.z *= a->settings->modelScale;
                            s.x += a->position.x;
                            s.y += a->position.y;
                            s.z += a->position.z;
                            if (!Camera_TestSphere(zview, &s, s.r))
                                a->flags |= ACTOR_CULLED;
                        }
                    }
            }
            if ((was & 4) && !(a->flags & ACTOR_CULLED))
                a->stateFlags |= ACTOR_STATE_JUST_VISIBLE;
            if (a->flags & ACTOR_DESPAWN_WHEN_CULLED) { if ((a->flags & ACTOR_CULLED) || a->fadeStep == 5) a->respawnTime++; else a->respawnTime = 0; }
            if (!g_GameState.pauseMode)
                Actor_UpdateButtons(a);
            (*(Vec3A *)&a->prevPosition) = (*(Vec3A *)&a->position);
        }
    }
    if (Event_IsActive() || g_GameState.pauseMode)
        return;
    for (i = 0; i < 4; i++)
    {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next)
        {
            if (n->actor->kind == 0)
                n->actor->aiEvents &= 0x40000;
            else
                n->actor->aiEvents &= 0x40008;
        }
    }
}
