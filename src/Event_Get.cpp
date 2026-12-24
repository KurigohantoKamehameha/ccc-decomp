#include "game/event_funcs.h"

extern "C" int g_Event;

int Event_Get(void)
{
    return g_Event;
}
