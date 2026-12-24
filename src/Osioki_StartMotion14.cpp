#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

void Osioki_StartMotion14(void)
{
    if (g_Osioki)
        Osioki_PlayMotion14((Osioki *)g_Osioki);
}
