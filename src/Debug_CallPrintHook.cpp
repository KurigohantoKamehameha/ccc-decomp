#include "game/debug_funcs.h"

typedef void (*Fn)(int, int, void *);
extern "C" Fn g_DebugPrintHook;

int Debug_CallPrintHook(int a, int b, void *c)
{
    if (g_DebugPrintHook)
        g_DebugPrintHook(a, b, c);
    return 0;
}
