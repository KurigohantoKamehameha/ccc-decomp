#include "game/area_trigger_funcs.h"

extern "C" int g_TriggerZone;

void AreaTrigger_SetZone(int x)
{
    g_TriggerZone = x;
}
