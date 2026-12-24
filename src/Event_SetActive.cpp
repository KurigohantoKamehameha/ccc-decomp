#include "game/event_funcs.h"
#include "game/script_context_globals.h"

void Event_SetActive(int p0)
{
    g_ScriptContext.eventActive = (p0 & 0xFF);
}
