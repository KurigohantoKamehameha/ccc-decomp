#include "game/area_trigger_funcs.h"

extern "C" int g_TriggerZone;

void AreaTrigger_SetZone(int x, int arg1, int arg2, int arg3)
{
    g_TriggerZone = x;
}
