#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/field_obj.h"
#include "game/script.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/shape_funcs.h"
#include "game/sphere_funcs.h"
#include "game/area_shape_globals.h"

struct TriggerZone : DesignMarker {
    short Id() const { return id & 0xFFFF; }
};

extern "C" {

void Actor_EnterTriggerZone(Actor *actor)
{
    Script *script = (Script *)Field_GetScript();
    int hasDesign = BgField_GetDesign();
    if (actor->stateFlags & ACTOR_STATE_BUSY)
        return;
    if ((actor->flags & ACTOR_USES_AI) && !(actor->flags & ACTOR_IS_MASTER))
        return;
    if (!hasDesign)
        return;
    if (!script)
        return;
    if (!Field_IsActive())
        return;
    ScriptContext_SetActor(actor);
    Vec3WA position;
    position.x = actor->pos.x;
    position.y = actor->pos.y;
    position.z = actor->pos.z;
    for (AreaShapeNode *node = (*(AreaShapeNode *)&g_AreaShapeList).next; node != ((AreaShapeNode *)&g_AreaShapeList); node = node->next) {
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
        if (!(0x80 & zone->flags)) {
            if (!Sphere_Overlaps((const Vec3Copy *)&position, (const Vec3Copy *)center, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint((const Vec4A *)center, (const Shape *)zone, (const Vec4A *)&position))
            continue;
        if (zone->flags & 0x80) {
            TriggerZone *current = (TriggerZone *)FieldTrigger_GetZone();
            if (zone == current)
                continue;
            int *entry = (int *)script->base + id;
            if (current) {
                Script *sub = &script->subs[2];
                if (sub->base + entry[2] == sub->base + *((int *)script->base + current->Id() + 2)) {
                    FieldTrigger_SetZone((int)zone);
                    continue;
                }
            }
            Script_PrepareSubAt(script, 2, entry[2]);
            Script_UpdateSub(script, 2);
            FieldTrigger_SetZone((int)zone);
        }
        continue;
    }
}
}
