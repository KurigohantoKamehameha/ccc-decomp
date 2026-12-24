#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerLastId;

void FieldTrigger_SetLastId(int x)
{
    g_TriggerLastId = x;
}
