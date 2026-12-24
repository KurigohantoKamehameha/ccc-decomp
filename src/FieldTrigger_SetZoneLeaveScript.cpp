#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerZoneLeaveScript;

void FieldTrigger_SetZoneLeaveScript(int x)
{
    g_TriggerZoneLeaveScript = x;
}
