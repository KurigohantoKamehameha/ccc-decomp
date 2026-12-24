#include "game/actor.h"
#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/field_obj.h"
#include "game/pad.h"
#include "game/save.h"
#include "game/script.h"
#include "game/vec_ops.h"

struct TriggerZone : DesignMarker {
    short Id() const { return id & 0xFFFF; }
};

extern "C" {
extern AreaShapeNode g_AreaShapeList;
Script *Field_GetScript(void);
int BgField_GetDesign(void);
int Event_IsActive(void);
int Field_IsActive(void);
void *Field_Get(void);
void FieldScene_ClearPadToggle(void *);
void ScriptContext_SetActor(Actor *);
int Sphere_Overlaps(const Vec3WA *, const Vec3WA *, float, float);
int Shape_ContainsPoint(const Vec3WA *, TriggerZone *, const Vec3WA *);
AreaShape *AreaShape_FindByShape(TriggerZone *);
int *FieldTrigger_GetScripts(void);
TriggerZone *FieldTrigger_GetCurrentAndScript(Vec3WA *);
void FieldTrigger_SetCurrent(TriggerZone *, int);
void FieldTrigger_ClearCurrent(void);
int FieldTrigger_GetLastId(void);
void FieldTrigger_SetLastId(int);
int FieldTrigger_GetLeaveScript(void);
TriggerZone *FieldTrigger_GetZone(void);
void FieldTrigger_SetZone(TriggerZone *);
int FieldTrigger_GetZoneLeaveScript(void);
void FieldTrigger_SetZoneLeaveScript(int);
void FieldTrigger_SetScriptValue(int);
void Script_PrepareSubAt(Script *, int, int);
}

inline int IsInside(AreaShape *area, TriggerZone *zone, const Vec3WA *point)
{
    const Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : (Vec3WA *)area->shape;
    return Shape_ContainsPoint(center, zone, point);
}

inline int IsPressed(const PadButton &button) { return (unsigned char)(button.pressed == 0); }

inline void ClearPadToggle()
{
    void *field = Field_Get();
    if (field)
        FieldScene_ClearPadToggle(field);
}

inline void Distance(Vec3WA &out, const Vec3WA &a, const Vec3WA &b) { Vec3WA t, r; Vfpu_Vec3Sub(&r, &a, &b); Copy(t, r); out = t; }

extern "C" void Actor_UpdateTriggerZone(Actor *actor, int force)
{
    Script *script = Field_GetScript();
    int hasDesign = BgField_GetDesign();
    TriggerZone *best = 0;
    float nearest = 999999.9f;
    if (actor->stateFlags & ACTOR_STATE_BUSY)
        return;
    if (!(actor->flags & ACTOR_USES_AI))
    {
    }
    else
        if (!(actor->flags & ACTOR_IS_MASTER))
            return;
    if (!hasDesign)
        return;
    if (!script)
        return;
    if (Event_IsActive() == 1 && !force)
        return;
    if (g_GameState.flags & 2)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3WA unused, position;
    position.x = actor->pos.x;
    position.y = actor->pos.y;
    position.z = actor->pos.z;
    if (actor->pendingTrigger != -1 && !force)
    {
        int *scripts = FieldTrigger_GetScripts();
        Script_PrepareSubAt(script, 1, scripts[actor->pendingTrigger]);
        Script_UpdateSub(script, 1);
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
        TriggerZone *current = FieldTrigger_GetCurrentAndScript(&unused);
        if (current)
        {
            AreaShape *area = AreaShape_FindByShape(current);
            if (!area || !IsInside(area, current, &position))
            {
                int leaveScript = FieldTrigger_GetLeaveScript();
                if (leaveScript)
                    Script_RunAt(script, (int *)leaveScript);
                FieldTrigger_ClearCurrent();
            }
        }
    }
    for (AreaShapeNode *node = g_AreaShapeList.next; node != &g_AreaShapeList; node = node->next)
    {
        AreaShape *area = node->shape;
        if (area->flags & 1)
            continue;
        if (!area->shape && !area->fieldObj && !area->owner)
            continue;
        TriggerZone *zone = (TriggerZone *)area->shape;
        Vec3WA *center = area->owner ? &((Actor *)area->owner)->position : &zone->position;
        short id = zone->Id();
        if (id == -1)
            continue;
        if ((actor->flags & ACTOR_USES_AI) && !(zone->flags & 0x8000))
            continue;
        if (!(actor->flags & ACTOR_USES_AI) && (zone->flags & 0x8000))
            continue;
        if (area->fieldObj && (area->fieldObj->flags & 0x10000))
            continue;
        if (!(0x80 & zone->flags))
        {
            if (!Sphere_Overlaps(&position, center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint(center, zone, &position))
            continue;
        if (zone->flags & 0x80)
        {
            TriggerZone *current = FieldTrigger_GetZone();
            if (zone == current)
                continue;
            int *entry = (int *)script->base + id;
            if (current && !force)
            {
                Script *sub = &script->subs[2];
                if (sub->base + entry[2] == sub->base + *((int *)script->base + current->Id() + 2))
                {
                    FieldTrigger_SetZone(zone);
                    continue;
                }
            }
            Script_PrepareSubAt(script, 2, entry[2]);
            Script_UpdateSub(script, 2);
            FieldTrigger_SetZone(zone);
            continue;
        }
        if (force)
            continue;
        if (zone->flags & 2)
        {
            if (!IsPressed(g_Pad.btn[9]))
            {
                if (!(zone->flags & 4))
                    continue;
            }
            else
                FieldTrigger_SetLastId(-1);
        }
        else
            if (!(zone->flags & 4))
                continue;
        float priority = 0.0f;
        if (best)
        {
            int bestKind = best->flags & 6;
            int kind = zone->flags & 6;
            if (bestKind == 6 && kind == 4)
                continue;
            if (kind == 6 && bestKind == 4)
                priority = 1.0f;
        }
        Vec3WA delta;
        Distance(delta, position, *center);
        float distance = Length(delta);
        do
        {
            if (nearest > distance)
                break;
            if (priority != 0.0f)
                break;
            goto next;
        }
        while (0);
        nearest = distance;
        best = zone;
    next:
    }
    if (best)
    {
        short id = best->Id();
        if (FieldTrigger_GetLastId() != id)
        {
            ClearPadToggle();
            FieldTrigger_SetCurrent(best, id);
            Script_PrepareSubAt(script, 1, *((int *)script->base + id + 2));
            Script_UpdateSub(script, 1);
            if (Event_IsActive())
            {
                FieldTrigger_SetLastId(-1);
                FieldTrigger_SetScriptValue(0);
            }
        }
    }
    if (actor->kind)
        return;
    TriggerZone *current = FieldTrigger_GetZone();
    if (!current)
        return;
    AreaShape *area = AreaShape_FindByShape(current);
    if (area && IsInside(area, current, &position))
        return;
    int leaveScript = FieldTrigger_GetZoneLeaveScript();
    if (leaveScript)
    {
        ClearPadToggle();
        Script_RunAt(script, (int *)leaveScript);
    }
    FieldTrigger_SetZoneLeaveScript(0);
    FieldTrigger_SetZone(0);
}
