#include "game/debug_funcs.h"
#include "game/debug_globals.h"

void Debug_SetPrintHook(void *f)
{
    g_DebugPrintHook = f;
}
