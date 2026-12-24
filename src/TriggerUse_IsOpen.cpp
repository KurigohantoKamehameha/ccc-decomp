#include "game/trigger_use_funcs.h"
#include "game/trigger_use_globals.h"

int TriggerUse_IsOpen(void)
{
    return g_TriggerUse != 0;
}
