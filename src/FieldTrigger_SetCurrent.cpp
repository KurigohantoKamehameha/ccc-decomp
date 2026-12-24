#include "game/field_trigger_funcs.h"
#include "game/field_trigger_globals.h"

void FieldTrigger_SetCurrent(int p0, int p1)
{
    g_TriggerCurrent = p0;
    g_TriggerCurrentId = p1;
    g_TriggerLastId = p1;
}
