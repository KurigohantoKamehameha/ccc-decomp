#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

void Osioki_EndEffect(void)
{
    if (g_Osioki)
        Osioki_DeleteEffect((Osioki *)g_Osioki);
}
