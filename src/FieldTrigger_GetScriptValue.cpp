#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerScriptValue;

int FieldTrigger_GetScriptValue(void)
{
    return g_TriggerScriptValue;
}
