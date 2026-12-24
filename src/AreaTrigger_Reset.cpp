#include "game/area_trigger_funcs.h"

extern "C" int g_TriggerZone;
extern "C" int g_TriggerZoneLeaveScript;
extern "C" int g_TriggerCurrent;
extern "C" int g_TriggerLeaveScript;
extern "C" int g_TriggerCurrentId;
extern "C" int g_TriggerLastId;
extern "C" int g_TriggerScriptValue;
extern "C" int g_TriggerScripts;

void AreaTrigger_Reset(int arg0, int arg1, int arg2, int arg3)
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
