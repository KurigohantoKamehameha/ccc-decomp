#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerLastId;

int FieldTrigger_GetLastId(void)
{
    return g_TriggerLastId;
}
