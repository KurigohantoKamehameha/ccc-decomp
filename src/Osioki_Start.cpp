#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_Start(void)
{
    if (g_Osioki)
        Osioki_StartClose((Osioki *)g_Osioki);
}
