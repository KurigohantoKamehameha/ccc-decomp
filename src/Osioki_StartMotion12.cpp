#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

void Osioki_StartMotion12(void)
{
    if (g_Osioki)
        Osioki_PlayMotion12((Osioki *)g_Osioki);
}
