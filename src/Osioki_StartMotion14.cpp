#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_StartMotion14(void)
{
    if (g_Osioki)
        Osioki_PlayMotion14((Osioki *)g_Osioki);
}
