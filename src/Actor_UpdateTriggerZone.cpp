#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
struct Shape { char p[0x28]; int id, flags; short Id() const { return id & 0xFFFF; } };
struct Obj { int flags; Shape *shape; Actor *fieldObj; Actor *owner; };
struct Node { Obj *obj; Node *next; };
struct Tab { char p[0x44]; int *base; };
struct Tab2 { char p[0x1C0]; Tab t; };
struct Scr { char p[0x44]; int *base; char q[0x34]; Tab2 *subs; };

struct Pad { char p[0x54]; int pressed9; int Idle() const { return (unsigned char)(pressed9 == 0); } };
extern "C" {
extern Node g_AreaShapeList; extern Pad g_Pad;
void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *); float Vfpu_Sqrtf(float);
Scr *Field_GetScript(void);
int BgField_GetDesign(void);
int Event_IsActive(void);
int Field_IsActive(void);
void ScriptContext_SetActor(Actor *);
int Sphere_Overlaps(const Vec3A *, const Vec3A *, float, float);
int Shape_ContainsPoint(const Vec3A *, Shape *, const Vec3A *);
Shape *FieldTrigger_GetZone(void);
void FieldTrigger_SetZone(Shape *);
void Script_PrepareSubAt(Scr *, int, int);
void Script_UpdateSub(Scr *, int);
int *FieldTrigger_GetScripts(void); void FieldTrigger_SetCurrent(Shape *, int); void FieldTrigger_SetLastId(int);
Shape *FieldTrigger_GetCurrentAndScript(Vec3A *); Obj *AreaShape_FindByShape(Shape *); int FieldTrigger_GetLeaveScript(void); void Script_RunAt(Scr *, int); void FieldTrigger_ClearCurrent(void);
int FieldTrigger_GetLastId(void); void *Field_Get(void); void FieldScene_ClearPadToggle(void *); void FieldTrigger_SetScriptValue(int); int FieldTrigger_GetZoneLeaveScript(void); void FieldTrigger_SetZoneLeaveScript(int);
}
inline int Inside(Obj *o, Shape *s, const Vec3A *p) { const Vec3A *b = o->owner ? ((Vec3A *)&o->owner->position) : (Vec3A *)o->shape; return Shape_ContainsPoint(b, s, p); }
inline void Leave() { void *f = Field_Get(); if (f) FieldScene_ClearPadToggle(f); }
inline void Copy(Vec3A &o, const Vec3A &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline Vec3A operator-(const Vec3A &a, const Vec3A &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); Vec3A o; Copy(o, r); return o; }
inline void Sub(Vec3A &d, const Vec3A &a, const Vec3A &b) { Vec3A t, r; Vfpu_Vec3Sub(&r, &a, &b); Copy(t, r); d = t; }
inline float Len(const Vec3A &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" void Actor_UpdateTriggerZone(Actor *actor, int force)
{
    Scr *scr = Field_GetScript();
    int ok = BgField_GetDesign();
    Shape *best = 0;
    float zqbd = 999999.9f;
    if (actor->stateFlags & 2)
        return;
    if (!(actor->flags & 0x800000))
    {
    }
    else
        if (!(actor->flags & 0x4000))
            return;
    if (!ok)
        return;
    if (!scr)
        return;
    if (Event_IsActive() == 1 && !force)
        return;
    if ((*(int *)&g_GameState.flags) & 2)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3A tmp, p;
    p.x = actor->pos.x;
    p.y = actor->pos.y;
    p.z = actor->pos.z;
    if (actor->pendingTrigger != -1 && !force)
    {
        int *r = FieldTrigger_GetScripts();
        Script_PrepareSubAt(scr, 1, r[actor->pendingTrigger]);
        Script_UpdateSub(scr, 1);
        actor->pendingTrigger = -1;
        if (Event_IsActive())
        {
            FieldTrigger_SetCurrent(0, -1);
            FieldTrigger_SetLastId(-1);
            return;
        }
    }
    if (actor->kind == 0 && !force)
    {
        Shape *ar = FieldTrigger_GetCurrentAndScript(&tmp);
        if (ar)
        {
            Obj *o = AreaShape_FindByShape(ar);
            if (!o || !Inside(o, ar, &p))
            {
                int e = FieldTrigger_GetLeaveScript();
                if (e)
                    Script_RunAt(scr, e);
                FieldTrigger_ClearCurrent();
            }
        }
    }
    for (Node *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next)
    {
        Obj *o = n->obj;
        if (o->flags & 1)
            continue;
        if (!o->shape && !o->fieldObj && !o->owner)
            continue;
        Shape *sh = o->shape;
        Vec3A *pos = o->owner ? ((Vec3A *)&o->owner->position) : (Vec3A *)sh;
        short id = sh->Id();
        if (id == -1)
            continue;
        if ((actor->flags & 0x800000) && !(sh->flags & 0x8000))
            continue;
        if (!(actor->flags & 0x800000) && (sh->flags & 0x8000))
            continue;
        if (o->fieldObj && (o->fieldObj->fade.from.v & 0x10000))
            continue;
        if (!(0x80 & sh->flags))
        {
            if (!Sphere_Overlaps(&p, pos, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint(pos, sh, &p))
            continue;
        if (sh->flags & 0x80)
        {
            Shape *cur = FieldTrigger_GetZone();
            if (sh == cur)
                continue;
            int *q = scr->base + id;
            if (cur && !force)
            {
                Tab *st = &scr->subs->t;
                if ((char *)st->base + q[2] == (char *)st->base + scr->base[cur->Id() + 2])
                {
                    FieldTrigger_SetZone(sh);
                    continue;
                }
            }
            Script_PrepareSubAt(scr, 2, q[2]);
            Script_UpdateSub(scr, 2);
            FieldTrigger_SetZone(sh);
            continue;
        }
        if (force)
            continue;
        if (sh->flags & 2)
        {
            if (!g_Pad.Idle())
            {
                if (!(sh->flags & 4))
                    continue;
            }
            else
                FieldTrigger_SetLastId(-1);
        }
        else
            if (!(sh->flags & 4))
                continue;
        float pri = 0.0f;
        if (best)
        {
            int bf = best->flags & 6;
            int af = sh->flags & 6;
            if (bf == 6 && af == 4)
                continue;
            if (af == 6 && bf == 4)
                pri = 1.0f;
        }
        Vec3A d;
        Sub(d, p, *pos);
        float dist = Len(d);
        do
        {
            if (zqbd > dist)
                break;
            if (pri != 0.0f)
                break;
            goto next;
        }
        while (0);
        zqbd = dist;
        best = sh;
    next:
        ;
    }
    if (best)
    {
        short id = best->Id();
        if (FieldTrigger_GetLastId() != id)
        {
            Leave();
            FieldTrigger_SetCurrent(best, id);
            Script_PrepareSubAt(scr, 1, scr->base[id + 2]);
            Script_UpdateSub(scr, 1);
            if (Event_IsActive())
            {
                FieldTrigger_SetLastId(-1);
                FieldTrigger_SetScriptValue(0);
            }
        }
    }
    if (actor->kind)
        return;
    Shape *ar = FieldTrigger_GetZone();
    if (!ar)
        return;
    Obj *o = AreaShape_FindByShape(ar);
    if (o && Inside(o, ar, &p))
        return;
    int e = FieldTrigger_GetZoneLeaveScript();
    if (e)
    {
        Leave();
        Script_RunAt(scr, e);
    }
    FieldTrigger_SetZoneLeaveScript(0);
    FieldTrigger_SetZone(0);
}
