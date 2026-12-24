#include "game/field_trigger_funcs.h"

extern "C" int g_TriggerCurrent;
extern "C" int g_TriggerCurrentId;
extern "C" int g_TriggerLastId;

void FieldTrigger_SetCurrent(int p0, int p1)
{
    g_TriggerCurrent = p0;
    g_TriggerCurrentId = p1;
    g_TriggerLastId = p1;
}
