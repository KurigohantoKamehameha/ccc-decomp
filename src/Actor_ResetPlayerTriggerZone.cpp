#include "game/actor_funcs.h"

extern "C" {
int Field_IsActive(void);
void FieldTrigger_SetZoneLeaveScript(int);
void FieldTrigger_SetZone(int);
}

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
