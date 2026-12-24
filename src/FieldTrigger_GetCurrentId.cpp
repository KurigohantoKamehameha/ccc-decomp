#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerCurrentId;

int FieldTrigger_GetCurrentId(void)
{
    return g_TriggerCurrentId;
}
