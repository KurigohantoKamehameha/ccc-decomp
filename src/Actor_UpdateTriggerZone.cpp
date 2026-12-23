#include "game/vec.h"
#include "game/actor.h"
struct Shape { char p[0x28]; int f28, f2C; short Id() const { return f28 & 0xFFFF; } };
struct Obj { int f0; Shape *shape; Actor *f8; Actor *fC; };
struct Node { Obj *obj; Node *next; };
struct Tab { char p[0x44]; int *f44; };
struct Tab2 { char p[0x1C0]; Tab t; };
struct Scr { char p[0x44]; int *f44; char q[0x34]; Tab2 *f7C; };
struct Me { char p[0xC]; int kind; char p10[0xC]; int f1C; char q[0x20]; int f40; char r[0x1CC]; Vec3A f210; char p220[0x1C8]; int f3E8; };
struct State { int f0, f4; };
struct Pad { char p[0x54]; int f54; int Idle() const { return (unsigned char)(f54 == 0); } };
extern "C" {
extern Node g_AreaShapeList; extern State g_GameState; extern Pad g_Pad;
void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *); float Vfpu_Sqrtf(float);
Scr *Field_GetScript(void);
int BgField_GetDesign(void);
int Event_IsActive(void);
int Field_IsActive(void);
void ScriptContext_SetActor(Me *);
int Sphere_Overlaps(const Vec3A *, const Vec3A *, float, float);
int Shape_ContainsPoint(const Vec3A *, Shape *, const Vec3A *);
Shape *FieldTrigger_GetZone(void);
void FieldTrigger_SetZone(Shape *);
void Script_PrepareSubAt(Scr *, int, int);
void Script_UpdateSub(Scr *, int);
int *func_0895BCA0(void); void FieldTrigger_SetCurrent(Shape *, int); void FieldTrigger_SetLastId(int);
Shape *FieldTrigger_GetCurrentAndScript(Vec3A *); Obj *AreaShape_FindByShape(Shape *); int FieldTrigger_GetLeaveScript(void); void Script_RunAt(Scr *, int); void FieldTrigger_ClearCurrent(void);
int FieldTrigger_GetLastId(void); void *Field_Get(void); void func_08967D0C(void *); void func_0895BB2C(int); int FieldTrigger_GetZoneLeaveScript(void); void FieldTrigger_SetZoneLeaveScript(int);
}
inline int Inside(Obj *o, Shape *s, const Vec3A *p) { const Vec3A *b = o->fC ? ((Vec3A *)&o->fC->position) : (Vec3A *)o->shape; return Shape_ContainsPoint(b, s, p); }
inline void Leave() { void *f = Field_Get(); if (f) func_08967D0C(f); }
inline void Copy(Vec3A &o, const Vec3A &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline Vec3A operator-(const Vec3A &a, const Vec3A &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); Vec3A o; Copy(o, r); return o; }
inline void Sub(Vec3A &d, const Vec3A &a, const Vec3A &b) { Vec3A t, r; Vfpu_Vec3Sub(&r, &a, &b); Copy(t, r); d = t; }
inline float Len(const Vec3A &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" void Actor_UpdateTriggerZone(Me *s, int force)
{
    Scr *scr = Field_GetScript();
    int ok = BgField_GetDesign();
    Shape *best = 0;
    float zqbd = 999999.9f;
    if (s->f40 & 2)
        return;
    if (!(s->f1C & 0x800000))
    {
    }
    else
        if (!(s->f1C & 0x4000))
            return;
    if (!ok)
        return;
    if (!scr)
        return;
    if (Event_IsActive() == 1 && !force)
        return;
    if (g_GameState.f4 & 2)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(s);
    Vec3A tmp, p;
    p.x = s->f210.x;
    p.y = s->f210.y;
    p.z = s->f210.z;
    if (s->f3E8 != -1 && !force)
    {
        int *r = func_0895BCA0();
        Script_PrepareSubAt(scr, 1, r[s->f3E8]);
        Script_UpdateSub(scr, 1);
        s->f3E8 = -1;
        if (Event_IsActive())
        {
            FieldTrigger_SetCurrent(0, -1);
            FieldTrigger_SetLastId(-1);
            return;
        }
    }
    if (s->kind == 0 && !force)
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
        if (o->f0 & 1)
            continue;
        if (!o->shape && !o->f8 && !o->fC)
            continue;
        Shape *sh = o->shape;
        Vec3A *pos = o->fC ? ((Vec3A *)&o->fC->position) : (Vec3A *)sh;
        short id = sh->Id();
        if (id == -1)
            continue;
        if ((s->f1C & 0x800000) && !(sh->f2C & 0x8000))
            continue;
        if (!(s->f1C & 0x800000) && (sh->f2C & 0x8000))
            continue;
        if (o->f8 && (o->f8->fade.from.v & 0x10000))
            continue;
        if (!(0x80 & sh->f2C))
        {
            if (!Sphere_Overlaps(&p, pos, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint(pos, sh, &p))
            continue;
        if (sh->f2C & 0x80)
        {
            Shape *cur = FieldTrigger_GetZone();
            if (sh == cur)
                continue;
            int *q = scr->f44 + id;
            if (cur && !force)
            {
                Tab *st = &scr->f7C->t;
                if ((char *)st->f44 + q[2] == (char *)st->f44 + scr->f44[cur->Id() + 2])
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
        if (sh->f2C & 2)
        {
            if (!g_Pad.Idle())
            {
                if (!(sh->f2C & 4))
                    continue;
            }
            else
                FieldTrigger_SetLastId(-1);
        }
        else
            if (!(sh->f2C & 4))
                continue;
        float pri = 0.0f;
        if (best)
        {
            int bf = best->f2C & 6;
            int af = sh->f2C & 6;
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
            Script_PrepareSubAt(scr, 1, scr->f44[id + 2]);
            Script_UpdateSub(scr, 1);
            if (Event_IsActive())
            {
                FieldTrigger_SetLastId(-1);
                func_0895BB2C(0);
            }
        }
    }
    if (s->kind)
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
