#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerScripts;

int FieldTrigger_GetScripts(void)
{
    return g_TriggerScripts;
}
