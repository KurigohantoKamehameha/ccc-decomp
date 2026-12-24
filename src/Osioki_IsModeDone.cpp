#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

int Osioki_IsModeDone(void)
{
    if (g_Osioki)
        return Osioki_GetModeDone(g_Osioki);
    return 0;
}
