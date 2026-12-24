#include "game/trigger_use_funcs.h"

extern "C" int g_TriggerUse;

int TriggerUse_IsOpen(void)
{
    return g_TriggerUse != 0;
}
