#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_StartMotion12(void)
{
    if (g_Osioki)
        Osioki_PlayMotion12((Osioki *)g_Osioki);
}
