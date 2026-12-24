#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerScriptValue;

void FieldTrigger_SetScriptValue(int x)
{
    g_TriggerScriptValue = x;
}
