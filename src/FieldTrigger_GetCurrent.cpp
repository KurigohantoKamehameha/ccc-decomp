#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerCurrent;

int FieldTrigger_GetCurrent(void)
{
    return g_TriggerCurrent;
}
