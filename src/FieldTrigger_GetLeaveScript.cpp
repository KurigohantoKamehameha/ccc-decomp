#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerLeaveScript;

int FieldTrigger_GetLeaveScript(void)
{
    return g_TriggerLeaveScript;
}
