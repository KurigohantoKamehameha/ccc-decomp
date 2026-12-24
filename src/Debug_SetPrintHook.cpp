#include "game/debug_funcs.h"

extern "C" void *g_DebugPrintHook;

void Debug_SetPrintHook(void *f)
{
    g_DebugPrintHook = f;
}
