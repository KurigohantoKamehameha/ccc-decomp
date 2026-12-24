#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"
#include "game/game_flags.h"

extern "C" GameCamera *g_Camera;

struct Eff {
    int flags;
};

extern "C" {
extern Actor g_ActorMgr[4];
extern int g_FrameIndex;
extern const double D_089AF150;
bool CharaRes_AllReady(void);
void FieldObj_UpdateAll(void);
int Event_IsActive(void);
void FieldObj_CollideActor(Actor *);
void FieldObj_CollidePairs(void);
void FieldObj_CollideActors(void);
void Shadow_BeginPass(void);
void Shadow_EndPass(void);
int Event_Get(void);
void MotionSet_Update(void *, int);
int Field_HasFlag(int);
void PaletteAnim_Update(PaletteAnim *);
int BgField_GetShadowCollision(void);
void Shadow_RenderModel(Eff *, Vec3WA *, unsigned int);
void GameCamera_ApplyViewport(GameCamera *, int);
int BgField_GetMap(void);
void Minimap_RevealAround(int, Vec3WA *, int);
}

inline float Sq(const Vec3WA &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline void SetAlpha(Actor *a, float f)
{
    a->model.flags |= 0x40;
    a->model.alpha = (int)(f * 255.0f);
}

extern "C" void Proc_UpdateCollisions(void)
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
            else if ((g_FrameIndex + a->kind) % 10 == 0 || !(((Eff *)a->effect)->flags & 1))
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
                Shadow_RenderModel((Eff *)a->effect, (Vec3WA *)&a->right, col);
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
            Minimap_RevealAround(BgField_GetMap(), &q->position, g_GameState.area);
    }
}
