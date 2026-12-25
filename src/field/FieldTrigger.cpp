#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/field_trigger_globals.h"

extern "C" {
extern int AreaTrigger_Reset();
extern int AreaTrigger_ClearCurrent();
extern int AreaTrigger_SetZone(int);
}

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

void FieldTrigger_SetCurrent(int p0, int p1)
{
    g_TriggerCurrent = p0;
    g_TriggerCurrentId = p1;
    g_TriggerLastId = p1;
}

int FieldTrigger_GetCurrent(void)
{
    return g_TriggerCurrent;
}

struct S1;

struct S1 {
    int leaveScript;
};

int FieldTrigger_GetCurrentAndScript(Vec3WA *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (!(p0 == 0)) {
        p0->leaveScript = g_TriggerLeaveScript;
    }
    return g_TriggerCurrent;
}

void FieldTrigger_SetLeaveScript(int x)
{
    g_TriggerLeaveScript = x;
}

int FieldTrigger_GetLeaveScript(void)
{
    return g_TriggerLeaveScript;
}

int FieldTrigger_GetCurrentId(void)
{
    return g_TriggerCurrentId;
}

void FieldTrigger_SetLastId(int x)
{
    g_TriggerLastId = x;
}

int FieldTrigger_GetLastId(void)
{
    return g_TriggerLastId;
}

void FieldTrigger_SetScriptValue(int x)
{
    g_TriggerScriptValue = x;
}

int FieldTrigger_GetScriptValue(void)
{
    return g_TriggerScriptValue;
}

void FieldTrigger_SetZone(int a)
{
    AreaTrigger_SetZone(a);
}

int FieldTrigger_GetZone(void)
{
    return g_TriggerZone;
}

void FieldTrigger_SetZoneLeaveScript(int x)
{
    g_TriggerZoneLeaveScript = x;
}

int FieldTrigger_GetZoneLeaveScript(void)
{
    return g_TriggerZoneLeaveScript;
}

int FieldTrigger_GetScripts(void)
{
    return g_TriggerScripts;
}

int FieldTrigger_GetCurrentActor(void)
{
    int r0 = FieldTrigger_GetCurrent();
    if (r0 == 0) {
        return 0;
    }
    AreaShape *r1 = AreaShape_FindByShape((void *)r0);
    if (r1 == 0) {
        return 0;
    }
    return (*(int *)&r1->owner);
}
