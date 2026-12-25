#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_status_funcs.h"
#include "game/frame_globals.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/minimap_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/proc_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/save.h"
#include "game/shadow_funcs.h"
#include "game/vec.h"
#include "game/vec_ops.h"

using namespace vec_ops;

extern "C" {
void DungeonHud_DrawNumberAt(Vec4 *, float, int, int, int, int, int, int);
}

void Proc_UpdateAnimations(void)
{
    if (!CharaRes_AllReady())
        return;
    int i;
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->hidden)
                continue;
            if (!(g_GameState.flags & GAME_DUNGEON)) {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED))
                    continue;
            }
            if (actor->flags & ACTOR_PLAYING_FIXED_MOTION)
                continue;
            Actor_UpdateScript(actor);
            Actor_UpdateBusyState(actor);
            if (actor->flags & ACTOR_RERUN_SCRIPT) {
                Actor_UpdateScript(actor);
                actor->flags &= ~ACTOR_RERUN_SCRIPT;
            }
        }
    }
}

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

struct V4 {
    float x, y, z, r;
} __attribute__((aligned(16)));

extern "C" {
int Camera_TestSphere(int *, V4 *, float);
}

void Proc_UpdateInput(void)
{
    ActorLink *h;
    ActorLink *n;
    int i;
    if (!CharaRes_AllReady())
        return;
    ActorMgr_ApplyHiddenRequest();
    if (!g_GameState.pauseMode) {
        for (i = 0; i <= 3; i++) {
            ActorLink *h = &(g_ActorMgr + i)->link;
            for (n = h->next; n != h; n = n->next) {
                Actor *a = n->actor;
                if (!a->nextHidden && !a->hidden) {
                    Actor_UpdateAutoBattle(a);
                    Actor_UpdateRespawn(a);
                }
            }
        }
    }
    for (i = 0; i <= 3; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        for (n = h->next; n != h;) {
            Actor *a = n->actor;
            n = n->next;
            if (ACTOR_STATE_DISABLED & a->stateFlags)
                continue;
            char go = 0;
            if ((a->flags & ACTOR_DESPAWN_WHEN_CULLED) && (a->respawnTime == 60 || Event_IsActive()))
                go = 1;
            if (a->flags & ACTOR_DESPAWN)
                go = 1;
            if (go) {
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
    else {
        Vec3A t;
        Vec3A *pt = &t;
        t.x = g_Camera->target.x;
        t.y = g_Camera->target.y;
        t.z = g_Camera->target.z;
        eye = t;
    }
    for (i = 0; i < 4; i++) {
        ActorLink *h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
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
            if (a->nextHidden) {
                a->hidden = a->nextHidden;
                a->nextHidden = 0;
            }
            a->stateFlags &= ~ACTOR_STATE_JUST_VISIBLE;
            if (!(a->flags & ACTOR_DEFEATED) && !a->safeTime) {
                if (a->fadeStep == 5 && (!(0x800000 & Field_GetFlags()) || !Event_IsActive()))
                    a->flags |= ACTOR_CULLED;
                else if (!(a->stateFlags & ACTOR_STATE_NO_CULLING)) {
                    int *zview = &(*(int *)&g_Camera->camera.dirty);
                    int vis = 1;
                    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON) {
                        Vec3A d;
                        Sub(d, eye, (*(Vec3A *)&a->position));
                        if (d.x * d.x + d.y * d.y + d.z * d.z < 36.0f || (a->aiFlags & 1))
                            vis = 0;
                    }
                    if (vis) {
                        V4 s;
                        Model_GetBoundSphere((Model *)((int *)&a->model.flags), (Vec3 *)&s, &s.r);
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
            if (a->flags & ACTOR_DESPAWN_WHEN_CULLED) {
                if ((a->flags & ACTOR_CULLED) || a->fadeStep == 5)
                    a->respawnTime++;
                else
                    a->respawnTime = 0;
            }
            if (!g_GameState.pauseMode)
                Actor_UpdateButtons(a);
            (*(Vec3A *)&a->prevPosition) = (*(Vec3A *)&a->position);
        }
    }
    if (Event_IsActive() || g_GameState.pauseMode)
        return;
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
            if (n->actor->kind == 0)
                n->actor->aiEvents &= 0x40000;
            else
                n->actor->aiEvents &= 0x40008;
        }
    }
}

struct Eff {
    int flags;
};

inline float Sq(const Vec3WA &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline void SetAlpha(Actor *a, float f)
{
    a->model.flags |= 0x40;
    a->model.alpha = (int)(f * 255.0f);
}

void Proc_UpdateCollisions(void)
{
    if (!CharaRes_AllReady())
        return;
    int i;
    ActorLink *h, *n;
    Actor *a;
    FieldObj_UpdateAll();
    ActorMgr_CollideActors();
    ActorMgr_CollideFieldObjs();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
            a = n->actor;
            if (a->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON)) {
                if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED))
                continue;
            if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && a->fadeStep == 5)
                continue;
            Actor_UpdateGround(a);
            FieldObj_CollideActor(a);
        }
    }
    FieldObj_CollidePairs();
    FieldObj_CollideActors();
    ActorMgr_UpdateReactions();
    Vec3WA t, pos, center, look;
    Vec3WA *pt = &t;
    {
        t.x = g_Camera->eye.x;
        t.y = g_Camera->eye.y;
        t.z = g_Camera->eye.z;
        look = t;
    }
    Actor *p = Actor_FindByKind(g_Camera->actorKind);
    if (p)
        Actor_GetPos(p, &center);
    else {
        Vec3WA t;
        Vec3WA *pt = &t;
        t.x = g_Camera->target.x;
        t.y = g_Camera->target.y;
        t.z = g_Camera->target.z;
        center = t;
    }
    if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON) || ((*(int *)&g_GameState.flags) & 0x80))
        Shadow_BeginPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
            a = n->actor;
            if (!a->hidden) {
                if (a->blinkTime && !(a->options & 0x580))
                    a->blinkTime--;
                if (a->firstLock && !(a->options & 0x40))
                    a->firstLock--;
                if (a->secondLock && !(a->options & 0x2000))
                    a->secondLock--;
                if ((a->stateFlags & ACTOR_STATE_INVISIBLE) && a->reappearDelay) {
                    a->reappearDelay--;
                    if (!a->reappearDelay)
                        Actor_Reappear(a);
                }
                if ((a->options & 0x8000) && a->safeTime)
                    a->safeTime--;
                if (a->frameCounter < 18000)
                    a->frameCounter++;
            }
            if (a->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            bool hide = false;
            Actor_GetPos(a, &pos);
            pos.y += 1.0f;
            {
                Vec3WA s;
                Vec3WA *ps = &s;
                Sub(s, pos, look);
                pos = s;
            }
            bool fade = false;
            if (!Event_Get()) {
                ActorSettings *sh = a->settings;
                float r = sh->radius;
                float d = r / 0.35;
                if (!(d <= r * 2.0f))
                    d = r * 2.0f;
                if (Sq(pos) < d * d) {
                    a->stateFlags |= ACTOR_STATE_NEAR_CAMERA;
                    hide = true;
                } else
                    a->stateFlags &= ~ACTOR_STATE_NEAR_CAMERA;
            }
            if (a->kind != 0 && !((*(int *)&g_GameState.flags) & 0x1000000)) {
                Vec3WA s;
                Vec3WA *ps = &s;
                Sub(s, a->position, center);
                pos = s;
                if (Sq(pos) > a->drawDistance * a->drawDistance)
                    hide = true;
            }
            if (a->flags & ACTOR_NO_DISTANCE_FADE)
                hide = false;
            if (hide) {
                if (a->flags & ACTOR_DISTANCE_FADING) {
                    if (a->fadeStep < 5)
                        a->fadeStep++;
                } else {
                    a->flags |= ACTOR_DISTANCE_FADING;
                    a->fadeStep = 1;
                }
                fade = true;
            } else if (a->flags & ACTOR_DISTANCE_FADING) {
                fade = true;
                a->fadeStep--;
                if (a->fadeStep == 0 || Event_IsActive()) {
                    a->fadeStep = 0;
                    a->flags &= ~ACTOR_DISTANCE_FADING;
                }
            }
            if (fade && !(a->flags & ACTOR_DEFEATED)) {
                float al = (1.0f - a->fadeStep / 5.0f) * Actor_GetFadeRate(a);
                SetAlpha(a, al);
            }
            if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON)) {
                if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && (a->flags & ACTOR_CULLED))
                continue;
            bool gone = false;
            if (!(a->flags & ACTOR_DISTANCE_FADING) && a->fadeStep == 5)
                gone = true;
            if (!a->hidden)
                MotionSet_Update(a->motionSet, (a->flags & ACTOR_CULLED) | gone);
            Actor_UpdateWorldMatrix(a);
            {
                int z = 0;
                a->model.f9 = z;
            }
            if ((a->stateFlags & ACTOR_STATE_JUST_VISIBLE) && !a->motion.ignoreRange)
                Actor_UpdateLookPose(a, 1);
            else if (!a->hidden && !((a->flags & ACTOR_CULLED) | gone))
                Actor_UpdateLookPose(a, 0);
            if (!gone && !Field_HasFlag(0x4000000))
                Actor_UpdateFootsteps(a, 0);
            if (a->flags & ACTOR_CULLED)
                continue;
            Actor_UpdateBlink(a);
            for (int k = 0; k < 4; k++)
                PaletteAnim_Update(&a->paletteAnims[k]);
            if (((*(int *)&g_GameState.flags) & GAME_DUNGEON) && !((*(int *)&g_GameState.flags) & 0x80))
                continue;
            if (a->flags & ACTOR_NO_SHADOW)
                continue;
            if (a->fadeStep == 5)
                continue;
            if (!BgField_GetShadowCollision())
                continue;
            if (!(Eff *)a->effect)
                continue;
            bool draw = false;
            if (a->kind == 0)
                draw = true;
            else if (((*(int *)&g_FrameIndex) + a->kind) % 10 == 0 || !(((Eff *)a->effect)->flags & 1))
                draw = true;
            else if ((a->moveFlags & (ACTOR_MOVE_POSITION | ACTOR_MOVE_TURN)) ||
                     (a->flags & ACTOR_PLAYING_FIXED_MOTION) || a->action)
                draw = true;
            if (!draw && !(a->flags & ACTOR_REDRAW_SHADOW))
                continue;
            float al = a->model.alpha / 255.0f;
            a->flags &= ~ACTOR_REDRAW_SHADOW;
            a->model.alpha = 255;
            a->model.flags |= 0x40;
            {
                unsigned col = 0x20FFFFFF;
                Shadow_RenderModel((Shadow *)((Eff *)a->effect), (ShadowView *)((Vec3WA *)&a->right), col);
            }
            SetAlpha(a, al);
        }
    }
    GameCamera_ApplyViewport(g_Camera, 0);
    if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON) || ((*(int *)&g_GameState.flags) & 0x80))
        Shadow_EndPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->actor;
            if (a->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (a->hidden)
                a->hidden--;
            if (!g_GameState.pauseMode)
                Actor_UpdateTriggerZone(a, 0);
            if (a->footprintDelay)
                a->footprintDelay--;
        }
    }
    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON) {
        Actor *q = Actor_FindByKind(0);
        if (q)
            Minimap_RevealAround((Minimap *)BgField_GetMap(), (Vec3 *)&q->position, g_GameState.area);
    }
}

struct ActorClass {
    char pad[0x1C04];
    virtual void v0();
    virtual void Draw();
};

struct Cmd {
    int op;
    void *fn;
    void *arg;
};

struct Ge {
    Cmd *cur;
};

template <class T> inline void Callback(void (*fn)(T *), void *arg)
{
    RenderQueue_Select(1);
    Cmd *c = ((Ge *)g_RenderQueue)->cur;
    c->op = 0x1B;
    c->fn = (void *)fn;
    c->arg = arg;
    ((Ge *)g_RenderQueue)->cur++;
    ((Ge *)g_RenderQueue)->cur->op = 0;
}

void Proc_Render3D(void)
{
    int i;
    ActorLink *n;
    if (!CharaRes_AllReady())
        return;
    if ((!((*(int *)&g_GameState.flags) & GAME_DUNGEON) || ((*(int *)&g_GameState.flags) & 0x80)) &&
        BgField_GetShadowCollision()) {
        Callback(ActorMgr_BeginShadows, 0);
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (!(int *)a->effect)
                    continue;
                if (a->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                    continue;
                if (a->flags & (ACTOR_CULLED | ACTOR_NO_SHADOW))
                    continue;
                if (a->fadeStep == 5)
                    continue;
                if (!(*((int *)a->effect) & 1))
                    continue;
                Callback(Actor_DrawShadow, a);
            }
        }
        Callback(ActorMgr_EndShadows, 0);
    }
    int m8 = FieldStatus_GetFlags();
    i = 0;
    for (; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                continue;
            if (a->flags & ACTOR_CULLED)
                continue;
            if (!Event_IsActive() && a->blinkTime && !(a->options & 0x580)) {
                if (a->blinkTime % 8 < 3)
                    continue;
            }
            if (a->fadeStep == 5)
                continue;
            Actor_ApplyOverlay(a);
            Actor_UpdateLightTint(a);
            ((ActorClass *)a)->Draw();
            Actor_EndOverlay(a);
            if (a->flags & ACTOR_DEFEATED)
                continue;
            if (!(m8 & 8))
                continue;
            if (i == 0)
                continue;
            if (a->kind == 2 || a->kind == 3)
                continue;
            if (Event_IsActive())
                continue;
            DungeonHud_DrawNumberAt((Vec4 *)&a->position, a->settings->radius, Chara_GetHp(a), Chara_GetMaxHp(a),
                Chara_GetMp(a), Chara_GetMaxMp(a), Chara_GetLevel(a), (int)(255.0f - a->fadeStep / 5.0f * 255.0f));
        }
    }
    BgField_RunAnimatedPass();
    FieldObj_DrawFirst();
    FieldObj_DrawNormal();
    BgField_RunOpaquePass();
    FieldObj_DrawLast();
    BgField_RunFadedPass();
}
