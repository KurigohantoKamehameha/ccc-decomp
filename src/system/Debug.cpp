#include "game/debug_funcs.h"
#include "game/debug_globals.h"

typedef void (*Fn)(int, int, void *);

int Debug_CallPrintHook(int a, int b, void *c)
{
    if ((*(Fn *)&g_DebugPrintHook))
        (*(Fn *)&g_DebugPrintHook)(a, b, c);
    return 0;
}

void Debug_SetPrintHook(void *hook)
{
    g_DebugPrintHook = hook;
}
