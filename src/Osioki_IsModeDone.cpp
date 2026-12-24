#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

int Osioki_IsModeDone(void)
{
    if (g_Osioki)
        return Osioki_GetModeDone(g_Osioki);
    return 0;
}
