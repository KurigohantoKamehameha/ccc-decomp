#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerZoneLeaveScript;

int FieldTrigger_GetZoneLeaveScript(void)
{
    return g_TriggerZoneLeaveScript;
}
