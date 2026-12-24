#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerZone;

int FieldTrigger_GetZone(void)
{
    return g_TriggerZone;
}
