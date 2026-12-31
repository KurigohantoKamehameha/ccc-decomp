#include "game/addr.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/area_trigger_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/field_trigger_globals.h"

void FieldTrigger_Init(void)
{
    AreaTrigger_Reset();
}

void FieldTrigger_Reset(void)
{
    AreaTrigger_Reset();
}

void FieldTrigger_ClearCurrent(void)
{
    AreaTrigger_ClearCurrent();
}

void FieldTrigger_SetCurrent(Addr current, int id)
{
    g_TriggerCurrent = current;
    g_TriggerCurrentId = id;
    g_TriggerLastId = id;
}

Addr FieldTrigger_GetCurrent(void)
{
    return g_TriggerCurrent;
}

Addr FieldTrigger_GetCurrentAndScript(Vec3WA *out)
{
    if (out != 0)
        *(int *)out = g_TriggerLeaveScript;
    return g_TriggerCurrent;
}

void FieldTrigger_SetLeaveScript(int script)
{
    g_TriggerLeaveScript = script;
}

int FieldTrigger_GetLeaveScript(void)
{
    return g_TriggerLeaveScript;
}

int FieldTrigger_GetCurrentId(void)
{
    return g_TriggerCurrentId;
}

void FieldTrigger_SetLastId(int id)
{
    g_TriggerLastId = id;
}

int FieldTrigger_GetLastId(void)
{
    return g_TriggerLastId;
}

void FieldTrigger_SetScriptValue(int value)
{
    g_TriggerScriptValue = value;
}

int FieldTrigger_GetScriptValue(void)
{
    return g_TriggerScriptValue;
}

void FieldTrigger_SetZone(Addr zone)
{
    AreaTrigger_SetZone(zone);
}

Addr FieldTrigger_GetZone(void)
{
    return g_TriggerZone;
}

void FieldTrigger_SetZoneLeaveScript(int script)
{
    g_TriggerZoneLeaveScript = script;
}

int FieldTrigger_GetZoneLeaveScript(void)
{
    return g_TriggerZoneLeaveScript;
}

Addr FieldTrigger_GetScripts(void)
{
    return g_TriggerScripts;
}

Addr FieldTrigger_GetCurrentActor(void)
{
    Addr current = FieldTrigger_GetCurrent();
    if (current == 0) {
        return 0;
    }
    AreaShape *areaShape = AreaShape_FindByShape((void *)current);
    if (areaShape == 0) {
        return 0;
    }
    return (*(int *)&areaShape->owner);
}
