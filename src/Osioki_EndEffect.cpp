#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_EndEffect(void)
{
    if (g_Osioki)
        Osioki_DeleteEffect((Osioki *)g_Osioki);
}
