#include "game/vec.h"
#include "game/actor.h"
struct Shape { char p[0x28]; int id, flags; short Id() const { return id & 0xFFFF; } };
struct Obj { int flags; Shape *shape; Actor *fieldObj; Actor *owner; };
struct Node { Obj *obj; Node *next; };
struct Tab { char p[0x44]; int *base; };
struct Tab2 { char p[0x1C0]; Tab t; };
struct Scr { char p[0x44]; int *base; char q[0x34]; Tab2 *subs; int Get(int i) { int r = (int)(base + i); return ((int *)r)[2]; } };

extern "C" {
extern Node g_AreaShapeList;
Scr *Field_GetScript(void);
int BgField_GetDesign(void);
int Field_IsActive(void);
void ScriptContext_SetActor(Actor *);
int Sphere_Overlaps(const Vec3A *, const Vec3A *, float, float);
int Shape_ContainsPoint(const Vec3A *, Shape *, const Vec3A *);
Shape *FieldTrigger_GetZone(void);
void FieldTrigger_SetZone(Shape *);
void Script_PrepareSubAt(Scr *, int, int);
void Script_UpdateSub(Scr *, int);
void Actor_EnterTriggerZone(Actor *actor)
{
    Scr *scr = Field_GetScript();
    int ok = BgField_GetDesign();
    if (actor->stateFlags & 2)
        return;
    if (!(actor->flags & 0x800000)) {
    } else if (!(actor->flags & 0x4000))
        return;
    if (!ok)
        return;
    if (!scr)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3A p;
    p.x = actor->pos.x;
    p.y = actor->pos.y;
    p.z = actor->pos.z;
    for (Node *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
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
        if (!(0x80 & sh->flags)) {
            if (!Sphere_Overlaps(&p, pos, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint(pos, sh, &p))
            continue;
        if (sh->flags & 0x80) {
            Shape *cur = FieldTrigger_GetZone();
            if (sh == cur)
                continue;
            int *q = scr->base + id;
            if (cur) {
                Tab *t = &scr->subs->t;
                if ((char *)t->base + q[2] == (char *)t->base + scr->base[cur->Id() + 2]) {
                    FieldTrigger_SetZone(sh);
                    continue;
                }
            }
            Script_PrepareSubAt(scr, 2, q[2]);
            Script_UpdateSub(scr, 2);
            FieldTrigger_SetZone(sh);
        }
        continue;
    }
}
}
