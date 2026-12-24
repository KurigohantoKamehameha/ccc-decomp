#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

void Osioki_Start(void)
{
    if (g_Osioki)
        Osioki_StartClose((Osioki *)g_Osioki);
}
