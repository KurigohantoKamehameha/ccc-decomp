#include "game/debug_funcs.h"
#include "game/power_funcs.h"
#include "game/debug_globals.h"

extern "C" int sceKernelCreateCallback(const char *, int (*)(int, int, void *), void *);
extern "C" int scePowerRegisterCallback(int, int);
extern "C" int g_PowerCallback;
extern "C" int g_PowerCallbackSlot;

int Power_RegisterCallback(void)
{
    g_PowerCallback = sceKernelCreateCallback("powerProc", Debug_CallPrintHook, 0);
    if (g_PowerCallback <= 0)
        return 0;
    g_PowerCallbackSlot = scePowerRegisterCallback(-1, g_PowerCallback);
    if (g_PowerCallbackSlot < 0)
        return 0;
    g_DebugPrintHook = 0;
    return 1;
}
