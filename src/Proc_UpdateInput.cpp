#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;
struct V4 { float x, y, z, r; } __attribute__((aligned(16)));
struct Actor; extern "C" Actor *Actor_FindNearestTarget(Actor *, float, int);

struct Node { Actor *a; Node *next; };
struct List { char p0[0x910]; Node head; char p918[4]; Node head2; char p924[0x12EC]; };
extern "C" { extern List g_ActorMgr[4]; int CharaRes_AllReady(void); void ActorMgr_ApplyHiddenRequest(void); void Actor_UpdateAutoBattle(Actor *); void Actor_UpdateRespawn(Actor *); int Event_IsActive(void); void Actor_DeleteEffect(Actor *); void ActorMgr_Unlink(Actor *); Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3A *); Actor *Actor_FindNearestTarget(Actor *, float, int); int Field_GetFlags(void); void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *); void Model_GetBoundSphere(int *, V4 *, float *); int Camera_TestSphere(int *, V4 *, float); void Actor_UpdateButtons(Actor *); }
inline void Sub(Vec3A &o, const Vec3A &a, const Vec3A &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" void Proc_UpdateInput(void)
{
    Node*h;
    Node *n;
    int i;
    if (!CharaRes_AllReady())
        return;
    ActorMgr_ApplyHiddenRequest();
    if (!g_GameState.pauseMode)
    {
        for (i = 0; i <= 3; i++)
        {
            Node *h = &(g_ActorMgr + i)->head2;
            for (n = h->next; n != h; n = n->next)
            {
                Actor *a = n->a;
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
        Node *h = &g_ActorMgr[i].head;
        for (n = h->next; n != h;)
        {
            Actor *a = n->a;
            n = n->next;
            if (0x4000 & a->stateFlags)
                continue;
            char go = 0;
            if ((a->flags & 0x200000) && (a->respawnTime == 60 || Event_IsActive()))
                go = 1;
            if (a->flags & 0x2000000)
                go = 1;
            if (go)
            {
                Actor_DeleteEffect(a);
                a->respawnTime = a->respawnEvent;
                a->flags |= 0x40000000;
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
        Node *h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next)
        {
            Actor *a = n->a;
            if (a->stateFlags & 0x4000)
                continue;
            if (!a->group)
                a->nearestTarget = Actor_FindNearestTarget(a, 8.1f, 0);
            else
                a->nearestTarget = Actor_FindNearestTarget(a, 99999.9f, 0);
            int was = a->flags;
            a->flags &= ~4;
            if (!g_GameState.pauseMode)
                a->flags &= ~0x400;
            if (a->nextHidden)
            {
                a->hidden = a->nextHidden;
                a->nextHidden = 0;
            }
            a->stateFlags &= ~8;
            if (!(a->flags & 0x80) && !a->safeTime)
            {
                if (a->fadeStep == 5 && (!(0x800000 & Field_GetFlags()) || !Event_IsActive()))
                    a->flags |= 4;
                else
                    if (!(a->stateFlags & 0x8000000))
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
                            Model_GetBoundSphere((int *)&a->resource.flags, &s, &s.r);
                            s.r *= a->settings->modelScale;
                            s.x *= a->settings->modelScale;
                            s.y *= a->settings->modelScale;
                            s.z *= a->settings->modelScale;
                            s.x += a->position.x;
                            s.y += a->position.y;
                            s.z += a->position.z;
                            if (!Camera_TestSphere(zview, &s, s.r))
                                a->flags |= 4;
                        }
                    }
            }
            if ((was & 4) && !(a->flags & 4))
                a->stateFlags |= 8;
            if (a->flags & 0x200000) { if ((a->flags & 4) || a->fadeStep == 5) a->respawnTime++; else a->respawnTime = 0; }
            if (!g_GameState.pauseMode)
                Actor_UpdateButtons(a);
            (*(Vec3A *)&a->prevPosition) = (*(Vec3A *)&a->position);
        }
    }
    if (Event_IsActive() || g_GameState.pauseMode)
        return;
    for (i = 0; i < 4; i++)
    {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next)
        {
            if (n->a->kind == 0)
                n->a->aiEvents &= 0x40000;
            else
                n->a->aiEvents &= 0x40008;
        }
    }
}
