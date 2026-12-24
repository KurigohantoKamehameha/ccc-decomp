#include "game/trigger_get_funcs.h"

extern "C" int g_TriggerGet;

int TriggerGet_IsOpen(void)
{
    return g_TriggerGet != 0;
}
