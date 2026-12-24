#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerLeaveScript;

void FieldTrigger_SetLeaveScript(int x)
{
    g_TriggerLeaveScript = x;
}
