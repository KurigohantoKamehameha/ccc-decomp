#include "game/vec.h"
#include "game/actor.h"
struct Eff { int f0; };
struct Node { Actor *a; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct State { int f0, f4; char p8[0x14]; int f1C; };
struct Cam { char p[0x330]; Vec3WA f330, f340; char p350[0x6C]; int f3BC; };
extern "C" {
extern Group g_ActorMgr[4]; extern State g_GameState; extern Cam *D_08A27468; extern int D_08A29758; extern const double D_089AF150;
bool CharaRes_AllReady(void); void FieldObj_UpdateAll(void); void func_0881644C(void); void func_08816138(void); int func_08805724(void);
void func_0882AE64(Actor *); void FieldObj_CollideActor(Actor *); void FieldObj_CollidePairs(void); void FieldObj_CollideActors(void); void func_08817134(void);
Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3WA *); void Shadow_BeginPass(void); void Shadow_EndPass(void); void func_0880AA50(Actor *);
int Event_Get(void); float func_0880A86C(Actor *); void MotionSet_Update(void *, int); void func_0880970C(Actor *); void func_0881FE50(Actor *, int);
int Field_HasFlag(int); void func_0880C6C8(Actor *, int); void func_0880B108(Actor *); void PaletteAnim_Update(ActorSlot *); int BgField_GetShadowCollision(void);
void Shadow_RenderModel(Eff *, Vec3WA *, unsigned int); void func_0882C4F0(Cam *, int); void func_0882B3FC(Actor *, int); int BgField_GetMap(void); void Minimap_RevealAround(int, Vec3WA *, int);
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
    FieldObj_UpdateAll(); func_0881644C(); func_08816138();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (a->stateFlags & 0x4000) continue;
            if (!(g_GameState.f4 & 0x40)) { if (!(a->flags & 0x1000) && (a->flags & 4) && !func_08805724()) continue; }
            else if (!(a->flags & 0x1000) && (a->flags & 4)) continue;
            if (!(a->flags & 0x1000) && a->f70 == 5) continue;
            func_0882AE64(a); FieldObj_CollideActor(a);
        }
    }
    FieldObj_CollidePairs(); FieldObj_CollideActors(); func_08817134();
    Vec3WA t, pos, center, look; Vec3WA *pt = &t;
    { t.x = D_08A27468->f340.x; t.y = D_08A27468->f340.y; t.z = D_08A27468->f340.z; look = t; }
    Actor *p = Actor_FindByKind(D_08A27468->f3BC);
    if (p) Actor_GetPos(p, &center);
    else { Vec3WA t; Vec3WA *pt = &t; t.x = D_08A27468->f330.x; t.y = D_08A27468->f330.y; t.z = D_08A27468->f330.z; center = t; }
    if (!(g_GameState.f4 & 0x40) || (g_GameState.f4 & 0x80)) Shadow_BeginPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (!a->hidden) {
                if (a->blinkTime && !(a->options & 0x580)) a->blinkTime--;
                if (a->firstLock && !(a->options & 0x40)) a->firstLock--;
                if (a->secondLock && !(a->options & 0x2000)) a->secondLock--;
                if ((a->stateFlags & 0x10000) && a->fE0) { a->fE0--; if (!a->fE0) func_0880AA50(a); }
                if ((a->options & 0x8000) && a->fE4) a->fE4--;
                if (a->f7C < 18000) a->f7C++;
            }
            if (a->stateFlags & 0x4000) continue;
            bool hide = false;
            Actor_GetPos(a, &pos);
            pos.y += 1.0f;
            { Vec3WA s; Vec3WA *ps = &s; Sub(s, pos, look); pos = s; }
            bool fade = false;
            if (!Event_Get()) { ActorSettings *sh = a->settings; float r = sh->radius; float d = r / 0.35; if (!(d <= r * 2.0f)) d = r * 2.0f; if (Sq(pos) < d * d) { a->stateFlags |= 0x40000000; hide = true; } else a->stateFlags &= ~0x40000000; }
            if (a->kind != 0 && !(g_GameState.f4 & 0x1000000)) {
                Vec3WA s; Vec3WA *ps = &s; Sub(s, a->position, center); pos = s;
                if (Sq(pos) > a->drawDistance * a->drawDistance) hide = true;
            }
            if (a->flags & 0x4000000) hide = false;
            if (hide) {
                if (a->flags & 0x2000) { if (a->f70 < 5) a->f70++; }
                else { a->flags |= 0x2000; a->f70 = 1; }
                fade = true;
            } else if (a->flags & 0x2000) {
                fade = true;
                a->f70--;
                if (a->f70 == 0 || func_08805724()) { a->f70 = 0; a->flags &= ~0x2000; }
            }
            if (fade && !(a->flags & 0x80)) {
                float al = (1.0f - a->f70 / 5.0f) * func_0880A86C(a);
                SetAlpha(a, al);
            }
            if (!(g_GameState.f4 & 0x40)) { if (!(a->flags & 0x1000) && (a->flags & 4) && !func_08805724()) continue; }
            else if (!(a->flags & 0x1000) && (a->flags & 4)) continue;
            bool gone = false;
            if (!(a->flags & 0x2000) && a->f70 == 5) gone = true;
            if (!a->hidden) MotionSet_Update(a->model, (a->flags & 4) | gone);
            func_0880970C(a);
            { int z = 0; a->resource.f9 = z; }
            if ((a->stateFlags & 8) && !a->motion.f23C) func_0881FE50(a, 1);
            else if (!a->hidden && !((a->flags & 4) | gone)) func_0881FE50(a, 0);
            if (!gone && !Field_HasFlag(0x4000000)) func_0880C6C8(a, 0);
            if (a->flags & 4) continue;
            func_0880B108(a);
            for (int k = 0; k < 4; k++) PaletteAnim_Update(&a->slots[k]);
            if ((g_GameState.f4 & 0x40) && !(g_GameState.f4 & 0x80)) continue;
            if (a->flags & 0x8000) continue;
            if (a->f70 == 5) continue;
            if (!BgField_GetShadowCollision()) continue;
            if (!((Eff *)a->effect)) continue;
            bool draw = false;
            if (a->kind == 0) draw = true;
            else if ((D_08A29758 + a->kind) % 10 == 0 || !(((Eff *)a->effect)->f0 & 1)) draw = true;
            else if ((a->fA80 & 3) || (a->flags & 8) || a->action) draw = true;
            if (!draw && !(a->flags & 0x1000000)) continue;
            float al = a->resource.alpha / 255.0f;
            a->flags &= ~0x1000000;
            a->resource.alpha = 255; a->resource.flags |= 0x40;
            { unsigned col = 0x20FFFFFF; Shadow_RenderModel(((Eff *)a->effect), ((Vec3WA *)&a->right), col); }
            SetAlpha(a, al);
        }
    }
    func_0882C4F0(D_08A27468, 0);
    if (!(g_GameState.f4 & 0x40) || (g_GameState.f4 & 0x80)) Shadow_EndPass();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->a;
            if (a->stateFlags & 0x4000) continue;
            if (a->hidden) a->hidden--;
            if (!g_GameState.f0) func_0882B3FC(a, 0);
            if (a->f958) a->f958--;
        }
    }
    if (g_GameState.f4 & 0x40) {
        Actor *q = Actor_FindByKind(0);
        if (q) Minimap_RevealAround(BgField_GetMap(), &q->position, g_GameState.f1C);
    }
}
