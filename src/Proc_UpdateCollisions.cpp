#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;
struct Eff { int flags; };
struct Node { Actor *a; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
extern "C" {
extern Group g_ActorMgr[4]; extern int g_FrameIndex; extern const double D_089AF150;
bool CharaRes_AllReady(void); void FieldObj_UpdateAll(void); void ActorMgr_CollideActors(void); void ActorMgr_CollideFieldObjs(void); int Event_IsActive(void);
void Actor_UpdateGround(Actor *); void FieldObj_CollideActor(Actor *); void FieldObj_CollidePairs(void); void FieldObj_CollideActors(void); void ActorMgr_UpdateReactions(void);
Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3WA *); void Shadow_BeginPass(void); void Shadow_EndPass(void); void Actor_Reappear(Actor *);
int Event_Get(void); float Actor_GetFadeRate(Actor *); void MotionSet_Update(void *, int); void Actor_UpdateWorldMatrix(Actor *); void Actor_UpdateLookPose(Actor *, int);
int Field_HasFlag(int); void Actor_UpdateFootsteps(Actor *, int); void Actor_UpdateBlink(Actor *); void PaletteAnim_Update(ActorSlot *); int BgField_GetShadowCollision(void);
void Shadow_RenderModel(Eff *, Vec3WA *, unsigned int); void GameCamera_ApplyViewport(GameCamera *, int); void Actor_UpdateTriggerZone(Actor *, int); int BgField_GetMap(void); void Minimap_RevealAround(int, Vec3WA *, int);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Sq(const Vec3WA &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
inline void SetAlpha(Actor *a, float f) { a->resource.flags |= 0x40; a->resource.alpha = (int)(f * 255.0f); }
extern "C" void Proc_UpdateCollisions(void)
{
    if (!CharaRes_AllReady()) return;
    int i; Node *h, *n;
    Actor *a;
    FieldObj_UpdateAll(); ActorMgr_CollideActors(); ActorMgr_CollideFieldObjs();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (a->stateFlags & 0x4000) continue;
            if (!((*(int *)&g_GameState.flags) & 0x40)) { if (!(a->flags & 0x1000) && (a->flags & 4) && !Event_IsActive()) continue; }
            else if (!(a->flags & 0x1000) && (a->flags & 4)) continue;
            if (!(a->flags & 0x1000) && a->fadeStep == 5) continue;
            Actor_UpdateGround(a); FieldObj_CollideActor(a);
        }
    }
    FieldObj_CollidePairs(); FieldObj_CollideActors(); ActorMgr_UpdateReactions();
    Vec3WA t, pos, center, look; Vec3WA *pt = &t;
    { t.x = g_Camera->eye.x; t.y = g_Camera->eye.y; t.z = g_Camera->eye.z; look = t; }
    Actor *p = Actor_FindByKind(g_Camera->actorKind);
    if (p) Actor_GetPos(p, &center);
    else { Vec3WA t; Vec3WA *pt = &t; t.x = g_Camera->target.x; t.y = g_Camera->target.y; t.z = g_Camera->target.z; center = t; }
    if (!((*(int *)&g_GameState.flags) & 0x40) || ((*(int *)&g_GameState.flags) & 0x80)) Shadow_BeginPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (!a->hidden) {
                if (a->blinkTime && !(a->options & 0x580)) a->blinkTime--;
                if (a->firstLock && !(a->options & 0x40)) a->firstLock--;
                if (a->secondLock && !(a->options & 0x2000)) a->secondLock--;
                if ((a->stateFlags & 0x10000) && a->reappearDelay) { a->reappearDelay--; if (!a->reappearDelay) Actor_Reappear(a); }
                if ((a->options & 0x8000) && a->safeTime) a->safeTime--;
                if (a->frameCounter < 18000) a->frameCounter++;
            }
            if (a->stateFlags & 0x4000) continue;
            bool hide = false;
            Actor_GetPos(a, &pos);
            pos.y += 1.0f;
            { Vec3WA s; Vec3WA *ps = &s; Sub(s, pos, look); pos = s; }
            bool fade = false;
            if (!Event_Get()) { ActorSettings *sh = a->settings; float r = sh->radius; float d = r / 0.35; if (!(d <= r * 2.0f)) d = r * 2.0f; if (Sq(pos) < d * d) { a->stateFlags |= 0x40000000; hide = true; } else a->stateFlags &= ~0x40000000; }
            if (a->kind != 0 && !((*(int *)&g_GameState.flags) & 0x1000000)) {
                Vec3WA s; Vec3WA *ps = &s; Sub(s, a->position, center); pos = s;
                if (Sq(pos) > a->drawDistance * a->drawDistance) hide = true;
            }
            if (a->flags & 0x4000000) hide = false;
            if (hide) {
                if (a->flags & 0x2000) { if (a->fadeStep < 5) a->fadeStep++; }
                else { a->flags |= 0x2000; a->fadeStep = 1; }
                fade = true;
            } else if (a->flags & 0x2000) {
                fade = true;
                a->fadeStep--;
                if (a->fadeStep == 0 || Event_IsActive()) { a->fadeStep = 0; a->flags &= ~0x2000; }
            }
            if (fade && !(a->flags & 0x80)) {
                float al = (1.0f - a->fadeStep / 5.0f) * Actor_GetFadeRate(a);
                SetAlpha(a, al);
            }
            if (!((*(int *)&g_GameState.flags) & 0x40)) { if (!(a->flags & 0x1000) && (a->flags & 4) && !Event_IsActive()) continue; }
            else if (!(a->flags & 0x1000) && (a->flags & 4)) continue;
            bool gone = false;
            if (!(a->flags & 0x2000) && a->fadeStep == 5) gone = true;
            if (!a->hidden) MotionSet_Update(a->model, (a->flags & 4) | gone);
            Actor_UpdateWorldMatrix(a);
            { int z = 0; a->resource.f9 = z; }
            if ((a->stateFlags & 8) && !a->motion.ignoreRange) Actor_UpdateLookPose(a, 1);
            else if (!a->hidden && !((a->flags & 4) | gone)) Actor_UpdateLookPose(a, 0);
            if (!gone && !Field_HasFlag(0x4000000)) Actor_UpdateFootsteps(a, 0);
            if (a->flags & 4) continue;
            Actor_UpdateBlink(a);
            for (int k = 0; k < 4; k++) PaletteAnim_Update(&a->slots[k]);
            if (((*(int *)&g_GameState.flags) & 0x40) && !((*(int *)&g_GameState.flags) & 0x80)) continue;
            if (a->flags & 0x8000) continue;
            if (a->fadeStep == 5) continue;
            if (!BgField_GetShadowCollision()) continue;
            if (!((Eff *)a->effect)) continue;
            bool draw = false;
            if (a->kind == 0) draw = true;
            else if ((g_FrameIndex + a->kind) % 10 == 0 || !(((Eff *)a->effect)->flags & 1)) draw = true;
            else if ((a->moveFlags & 3) || (a->flags & 8) || a->action) draw = true;
            if (!draw && !(a->flags & 0x1000000)) continue;
            float al = a->resource.alpha / 255.0f;
            a->flags &= ~0x1000000;
            a->resource.alpha = 255; a->resource.flags |= 0x40;
            { unsigned col = 0x20FFFFFF; Shadow_RenderModel(((Eff *)a->effect), ((Vec3WA *)&a->right), col); }
            SetAlpha(a, al);
        }
    }
    GameCamera_ApplyViewport(g_Camera, 0);
    if (!((*(int *)&g_GameState.flags) & 0x40) || ((*(int *)&g_GameState.flags) & 0x80)) Shadow_EndPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->a;
            if (a->stateFlags & 0x4000) continue;
            if (a->hidden) a->hidden--;
            if (!g_GameState.pauseMode) Actor_UpdateTriggerZone(a, 0);
            if (a->footprintDelay) a->footprintDelay--;
        }
    }
    if ((*(int *)&g_GameState.flags) & 0x40) {
        Actor *q = Actor_FindByKind(0);
        if (q) Minimap_RevealAround(BgField_GetMap(), &q->position, g_GameState.area);
    }
}
