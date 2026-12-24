#include "game/actor_funcs.h"
#include "game/field_funcs.h"
#include "game/field_trigger_funcs.h"

void Actor_ResetPlayerTriggerZone(void)
{
    Actor *player = Actor_FindByKind(0);
    if (player) {
        if (Field_IsActive()) {
            FieldTrigger_SetZoneLeaveScript(0);
            FieldTrigger_SetZone(0);
        }
        Actor_UpdateTriggerZone(player, 1);
    }
}
