#include "game/event_funcs.h"
#include "game/script_context_globals.h"

unsigned char Event_IsActive(void)
{
    return g_ScriptContext.eventActive;
}
