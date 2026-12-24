#include "game/trigger_get_funcs.h"
#include "game/trigger_get_globals.h"

int TriggerGet_IsOpen(void)
{
    return g_TriggerGet != 0;
}
