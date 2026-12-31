#include "game/ref.h"
#include "game/addr.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/dispatch.h"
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
#include "game/shadow.h"
#include "game/shadow_funcs.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/force_inline.h"
#include "game/render_queue.h"
#include "game/actor_kinds.h"
#include "game/field_scene.h"
#include "game/model.h"
#include "game/ai_events.h"
#include "game/actor_fade.h"

using namespace vec_ops;

extern "C" {
void DungeonHud_DrawNumberAt(float, Vec4 *, int, int, int, int, Addr, int);
}

void Proc_UpdateAnimations(void)
{
    if (!CharaRes_AllReady())
        return;
    int i;
    for (i = 0; i < 4; i++) {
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
    ActorLink *node;
    if (!CharaRes_AllReady())
        return;
    GameCamera_SmoothYaw(g_Camera);
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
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
            Actor_UpdatePathFollow(actor);
            Actor_UpdateMovement(actor);
            Actor_UpdateFade(actor);
            Actor_UpdateFace(actor);
            Actor_UpdateTint(actor);
            Actor_UpdateOverlay(actor);
            if (!(actor->flags & ACTOR_PLAYING_FIXED_MOTION))
                Actor_UpdateSteering(actor);
        }
    }
}

FORCE_INLINE void DespawnIfDone(Actor *actor)
{
    bool despawn = false;
    if ((actor->flags & ACTOR_DESPAWN_WHEN_CULLED) && (actor->respawnTime == 60 || Event_IsActive()))
        despawn = true;
    if (actor->flags & ACTOR_DESPAWN)
        despawn = true;
    if (despawn) {
        Actor_DeleteEffect(actor);
        actor->respawnTime = actor->respawnEvent;
        actor->flags |= ACTOR_WAITING_RESPAWN;
        actor->flags &= ~ACTOR_DESPAWN;
        ActorMgr_Unlink(actor);
    }
}

FORCE_INLINE void CullByCamera(Actor *actor, Camera *camera, Vec4A &sphere)
{
    Model_GetBoundSphere(&actor->model, (Vec3 *)&sphere, &sphere.w);
    sphere.w *= actor->settings->modelScale;
    sphere.x *= actor->settings->modelScale;
    sphere.y *= actor->settings->modelScale;
    sphere.z *= actor->settings->modelScale;
    sphere.x += actor->position.x;
    sphere.y += actor->position.y;
    sphere.z += actor->position.z;
    if (!Camera_TestSphere(camera, &sphere, sphere.w))
        actor->flags |= ACTOR_CULLED;
}

FORCE_INLINE void CullActor(Actor *actor, Vec3A &eye)
{
    if (!(actor->flags & ACTOR_DEFEATED) && !actor->safeTime) {
        if (actor->fadeStep == ACTOR_FADE_STEPS && (!(Field_GetFlags() & 0x800000) || !Event_IsActive()))
            actor->flags |= ACTOR_CULLED;
        else if (!(actor->stateFlags & ACTOR_STATE_NO_CULLING)) {
            Camera *camera = &g_Camera->camera;
            bool testCamera = true;
            if (g_GameState.flags & GAME_DUNGEON) {
                Vec3A offset;
                Sub(offset, eye, *(Vec3A *)&actor->position);
                if (LengthSquared(offset) < 36.0f || (actor->aiFlags & 1))
                    testCamera = false;
            }
            if (testCamera) {
                Vec4A sphere;
                CullByCamera(actor, camera, sphere);
            }
        }
    }
}

FORCE_INLINE void CountCulledFrames(Actor *actor)
{
    if (actor->flags & ACTOR_DESPAWN_WHEN_CULLED) {
        if ((actor->flags & ACTOR_CULLED) || actor->fadeStep == ACTOR_FADE_STEPS)
            actor->respawnTime++;
        else
            actor->respawnTime = 0;
    }
}

FORCE_INLINE void GetCameraTarget(Vec3A &eye)
{
    Actor *target = Actor_FindByKind(g_Camera->actorKind);
    if (target)
        Actor_GetPos(target, &eye);
    else {
        Vec3A targetPos;
        Vec3A *pt = &targetPos;
        targetPos.x = g_Camera->target.x;
        targetPos.y = g_Camera->target.y;
        targetPos.z = g_Camera->target.z;
        eye = targetPos;
    }
}

void Proc_UpdateInput(void)
{
    ActorLink *head;
    ActorLink *node;
    int i;
    if (!CharaRes_AllReady())
        return;
    ActorMgr_ApplyHiddenRequest();
    if (!g_GameState.pauseMode) {
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].link;
            for (node = head->next; node != head; node = node->next) {
                Actor *actor = node->actor;
                if (!actor->nextHidden && !actor->hidden) {
                    Actor_UpdateAutoBattle(actor);
                    Actor_UpdateRespawn(actor);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (node = head->next; node != head;) {
            Actor *actor = node->actor;
            node = node->next;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            DespawnIfDone(actor);
        }
    }
    Vec3A eye;
    GetCameraTarget(eye);
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (!actor->group)
                actor->nearestTarget = Actor_FindNearestTarget(actor, 8.1f, 0);
            else
                actor->nearestTarget = Actor_FindNearestTarget(actor, 99999.9f, 0);
            int oldFlags = actor->flags;
            actor->flags &= ~ACTOR_CULLED;
            if (!g_GameState.pauseMode)
                actor->flags &= ~0x400;
            if (actor->nextHidden) {
                actor->hidden = actor->nextHidden;
                actor->nextHidden = 0;
            }
            actor->stateFlags &= ~ACTOR_STATE_JUST_VISIBLE;
            CullActor(actor, eye);
            if ((oldFlags & ACTOR_CULLED) && !(actor->flags & ACTOR_CULLED))
                actor->stateFlags |= ACTOR_STATE_JUST_VISIBLE;
            CountCulledFrames(actor);
            if (!g_GameState.pauseMode)
                Actor_UpdateButtons(actor);
            actor->prevPosition = actor->position;
        }
    }
    if (Event_IsActive() || g_GameState.pauseMode)
        return;
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            if (node->actor->kind == ACTOR_KIND_PLAYER)
                node->actor->aiEvents &= AI_EVENT_ENEMY_NEAR;
            else
                node->actor->aiEvents &= AI_EVENT_ENEMY_NEAR | AI_EVENT_OPENED_TREASURE;
        }
    }
}

inline void SetAlpha(Actor *actor, float alpha)
{
    actor->model.flags |= MODEL_ALPHA_SET;
    actor->model.alpha = (int)(alpha * 255.0f);
}

FORCE_INLINE void CountDownTimers(Actor *actor)
{
    if (!actor->hidden) {
        if (actor->blinkTime && !(actor->options & 0x580))
            actor->blinkTime--;
        if (actor->firstLock && !(actor->options & 0x40))
            actor->firstLock--;
        if (actor->secondLock && !(actor->options & 0x2000))
            actor->secondLock--;
        if ((actor->stateFlags & ACTOR_STATE_INVISIBLE) && actor->reappearDelay) {
            actor->reappearDelay--;
            if (!actor->reappearDelay)
                Actor_Reappear(actor);
        }
        if ((actor->options & 0x8000) && actor->safeTime)
            actor->safeTime--;
        if (actor->frameCounter < 18000)
            actor->frameCounter++;
    }
}

FORCE_INLINE void UpdateShadow(Actor *actor)
{
    if ((g_GameState.flags & GAME_DUNGEON) && !(g_GameState.flags & GAME_DUNGEON_SHADOWS))
        return;
    if (actor->flags & ACTOR_NO_SHADOW)
        return;
    if (actor->fadeStep == ACTOR_FADE_STEPS)
        return;
    if (!BgField_GetShadowCollision())
        return;
    if (!actor->effect)
        return;
    bool draw = false;
    if (actor->kind == ACTOR_KIND_PLAYER)
        draw = true;
    else if (((*(int *)&g_FrameIndex) + actor->kind) % 10 == 0 || !(*(int *)actor->effect & SHADOW_RENDERED))
        draw = true;
    else if ((actor->moveFlags & (ACTOR_MOVE_POSITION | ACTOR_MOVE_TURN)) ||
             (actor->flags & ACTOR_PLAYING_FIXED_MOTION) || actor->action)
        draw = true;
    if (!draw && !(actor->flags & ACTOR_REDRAW_SHADOW))
        return;
    float alpha = actor->model.alpha / 255.0f;
    actor->flags &= ~ACTOR_REDRAW_SHADOW;
    actor->model.alpha = 255;
    actor->model.flags |= MODEL_ALPHA_SET;
    {
        unsigned color = 0x20FFFFFF;
        Shadow_RenderModel((Shadow *)actor->effect, (ShadowView *)&actor->right, color);
    }
    SetAlpha(actor, alpha);
}

FORCE_INLINE void RevealMinimap()
{
    if (g_GameState.flags & GAME_DUNGEON) {
        Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
        if (player)
            Minimap_RevealAround((Minimap *)BgField_GetMap(), (Vec3 *)&player->position, g_GameState.area);
    }
}

FORCE_INLINE float NearDistance(Actor *actor)
{
    ActorSettings *settings = actor->settings;
    float radius = settings->radius;
    float nearDistance = radius / 0.35;
    if (nearDistance > radius * 2.0f)
        nearDistance = radius * 2.0f;
    return nearDistance;
}

void Proc_UpdateCollisions(void)
{
    if (!CharaRes_AllReady())
        return;
    int i;
    ActorLink *head, *node;
    Actor *actor;
    FieldObj_UpdateAll();
    ActorMgr_CollideActors();
    ActorMgr_CollideFieldObjs();
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            actor = node->actor;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (!(g_GameState.flags & GAME_DUNGEON)) {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED))
                continue;
            if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && actor->fadeStep == ACTOR_FADE_STEPS)
                continue;
            Actor_UpdateGround(actor);
            FieldObj_CollideActor(actor);
        }
    }
    FieldObj_CollidePairs();
    FieldObj_CollideActors();
    ActorMgr_UpdateReactions();
    Vec3WA temp, pos, center, look;
    Vec3WA *pt = &temp;
    {
        temp.x = g_Camera->eye.x;
        temp.y = g_Camera->eye.y;
        temp.z = g_Camera->eye.z;
        look = temp;
    }
    Actor *target = Actor_FindByKind(g_Camera->actorKind);
    if (target)
        Actor_GetPos(target, &center);
    else {
        Vec3WA temp;
        Vec3WA *pt = &temp;
        temp.x = g_Camera->target.x;
        temp.y = g_Camera->target.y;
        temp.z = g_Camera->target.z;
        center = temp;
    }
    if (!(g_GameState.flags & GAME_DUNGEON) || (g_GameState.flags & GAME_DUNGEON_SHADOWS))
        Shadow_BeginPass();
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            actor = node->actor;
            CountDownTimers(actor);
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            bool hide = false;
            Actor_GetPos(actor, &pos);
            pos.y += 1.0f;
            {
                Vec3WA offset;
                Vec3WA *ps = &offset;
                Sub(offset, pos, look);
                pos = offset;
            }
            bool fade = false;
            if (!Event_Get()) {
                float nearDistance = NearDistance(actor);
                if (LengthSquared(pos) < nearDistance * nearDistance) {
                    actor->stateFlags |= ACTOR_STATE_NEAR_CAMERA;
                    hide = true;
                } else
                    actor->stateFlags &= ~ACTOR_STATE_NEAR_CAMERA;
            }
            if (actor->kind != ACTOR_KIND_PLAYER && !(g_GameState.flags & GAME_NO_DISTANCE_FADE)) {
                Vec3WA offset;
                Vec3WA *ps = &offset;
                Sub(offset, actor->position, center);
                pos = offset;
                if (LengthSquared(pos) > actor->drawDistance * actor->drawDistance)
                    hide = true;
            }
            if (actor->flags & ACTOR_NO_DISTANCE_FADE)
                hide = false;
            if (hide) {
                if (actor->flags & ACTOR_DISTANCE_FADING) {
                    if (actor->fadeStep < ACTOR_FADE_STEPS)
                        actor->fadeStep++;
                } else {
                    actor->flags |= ACTOR_DISTANCE_FADING;
                    actor->fadeStep = 1;
                }
                fade = true;
            } else if (actor->flags & ACTOR_DISTANCE_FADING) {
                fade = true;
                actor->fadeStep--;
                if (actor->fadeStep == 0 || Event_IsActive()) {
                    actor->fadeStep = 0;
                    actor->flags &= ~ACTOR_DISTANCE_FADING;
                }
            }
            if (fade && !(actor->flags & ACTOR_DEFEATED)) {
                float alpha = (1.0f - actor->fadeStep / (float)ACTOR_FADE_STEPS) * Actor_GetFadeRate(actor);
                SetAlpha(actor, alpha);
            }
            if (!(g_GameState.flags & GAME_DUNGEON)) {
                if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED) && !Event_IsActive())
                    continue;
            } else if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->flags & ACTOR_CULLED))
                continue;
            bool fadedOut = false;
            if (!(actor->flags & ACTOR_DISTANCE_FADING) && actor->fadeStep == ACTOR_FADE_STEPS)
                fadedOut = true;
            if (!actor->hidden)
                MotionSet_Update(actor->motionSet, (actor->flags & ACTOR_CULLED) | fadedOut);
            Actor_UpdateWorldMatrix(actor);
            {
                int zero = 0;
                actor->model.f9 = zero;
            }
            if ((actor->stateFlags & ACTOR_STATE_JUST_VISIBLE) && !actor->motion.ignoreRange)
                Actor_UpdateLookPose(actor, 1);
            else if (!actor->hidden && !((actor->flags & ACTOR_CULLED) | fadedOut))
                Actor_UpdateLookPose(actor, 0);
            if (!fadedOut && !Field_HasFlag(FIELD_NO_FOOTSTEPS))
                Actor_UpdateFootsteps(actor, 0);
            if (actor->flags & ACTOR_CULLED)
                continue;
            Actor_UpdateBlink(actor);
            for (int slot = 0; slot < 4; slot++)
                PaletteAnim_Update(&actor->paletteAnims[slot]);
            UpdateShadow(actor);
        }
    }
    GameCamera_ApplyViewport(g_Camera, 0);
    if (!(g_GameState.flags & GAME_DUNGEON) || (g_GameState.flags & GAME_DUNGEON_SHADOWS))
        Shadow_EndPass();
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->hidden)
                actor->hidden--;
            if (!g_GameState.pauseMode)
                Actor_UpdateTriggerZone(actor, 0);
            if (actor->footprintDelay)
                actor->footprintDelay--;
        }
    }
    RevealMinimap();
}

struct ActorView {
    char pad[0x1C04];
    VTABLE
    VIRTUAL_DTOR(ActorView);
    VIRTUAL(2, void, Draw, (), (void *), (self));
};

struct Cmd {
    int op;
    REF(void) fn;
    REF(void) arg;
};

struct Ge {
    REF(Cmd) cur;
};

template <class T> inline void QueueCallback(void (*fn)(T *), void *arg)
{
    RenderQueue_Select(RENDER_QUEUE_OVERLAY);
    Cmd *cmd = ((Ge *)g_RenderQueue)->cur;
    cmd->op = QUEUE_CALLBACK;
    cmd->fn = (void *)fn;
    cmd->arg = arg;
    ((Ge *)g_RenderQueue)->cur++;
    ((Ge *)g_RenderQueue)->cur->op = 0;
}

void Proc_Render3D(void)
{
    int i;
    ActorLink *node;
    if (!CharaRes_AllReady())
        return;
    if ((!(g_GameState.flags & GAME_DUNGEON) || (g_GameState.flags & GAME_DUNGEON_SHADOWS)) &&
        BgField_GetShadowCollision()) {
        QueueCallback(ActorMgr_BeginShadows, 0);
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (node = head->next; node != head; node = node->next) {
                Actor *actor = node->actor;
                if (!actor->effect)
                    continue;
                if (actor->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                    continue;
                if (actor->flags & (ACTOR_CULLED | ACTOR_NO_SHADOW))
                    continue;
                if (actor->fadeStep == ACTOR_FADE_STEPS)
                    continue;
                if (!(((Shadow *)actor->effect)->flags & SHADOW_RENDERED))
                    continue;
                QueueCallback(Actor_DrawShadow, actor);
            }
        }
        QueueCallback(ActorMgr_EndShadows, 0);
    }
    int statusFlags = FieldStatus_GetFlags();
    i = 0;
    for (; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                continue;
            if (actor->flags & ACTOR_CULLED)
                continue;
            if (!Event_IsActive() && actor->blinkTime && !(actor->options & 0x580)) {
                if (actor->blinkTime % 8 < 3)
                    continue;
            }
            if (actor->fadeStep == ACTOR_FADE_STEPS)
                continue;
            Actor_ApplyOverlay(actor);
            Actor_UpdateLightTint(actor);
            ((ActorView *)actor)->Draw();
            Actor_EndOverlay(actor);
            if (actor->flags & ACTOR_DEFEATED)
                continue;
            if (!(statusFlags & 8))
                continue;
            if (i == 0)
                continue;
            if (actor->kind == ACTOR_KIND_RIVAL_MASTER || actor->kind == ACTOR_KIND_RIVAL_SERVANT)
                continue;
            if (Event_IsActive())
                continue;
            DungeonHud_DrawNumberAt(actor->settings->radius, (Vec4 *)&actor->position, Chara_GetHp(actor),
                Chara_GetMaxHp(actor), Chara_GetMp(actor), Chara_GetMaxMp(actor), Chara_GetLevel(actor),
                (int)(255.0f - actor->fadeStep / (float)ACTOR_FADE_STEPS * 255.0f));
        }
    }
    BgField_RunAnimatedPass();
    FieldObj_DrawFirst();
    FieldObj_DrawNormal();
    BgField_RunOpaquePass();
    FieldObj_DrawLast();
    BgField_RunFadedPass();
}
