#include "game/ref.h"
#include "game/debug_funcs.h"
#include "game/debug_globals.h"

typedef void (*Fn)(int, int, void *);

int Debug_CallPowerHook(int a, int b, void *c)
{
    if (g_DebugPowerHook)
        ((Fn)g_DebugPowerHook)(a, b, c);
    return 0;
}

void Debug_SetPowerHook(void *hook)
{
    g_DebugPowerHook = hook;
}
