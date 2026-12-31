#include "game/addr.h"
#include "game/area_trigger_funcs.h"
#include "game/field_trigger_globals.h"

void AreaTrigger_Reset(void)
{
    g_TriggerZone = 0;
    g_TriggerZoneLeaveScript = 0;
    g_TriggerCurrent = 0;
    g_TriggerLeaveScript = 0;
    g_TriggerCurrentId = -1;
    g_TriggerLastId = -1;
    g_TriggerScriptValue = 0;
    g_TriggerScripts = 0;
}

void AreaTrigger_ClearCurrent(void)
{
    g_TriggerCurrent = 0;
    g_TriggerLeaveScript = 0;
    g_TriggerCurrentId = -1;
    g_TriggerLastId = -1;
    g_TriggerScriptValue = 0;
    g_TriggerScripts = 0;
}

void AreaTrigger_SetZone(Addr zone)
{
    g_TriggerZone = zone;
}
