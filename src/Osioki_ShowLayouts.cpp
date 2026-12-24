#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_ShowLayouts(unsigned char a)
{
    if (g_Osioki)
        Osioki_ToggleLayoutFlags((Osioki *)g_Osioki, a);
}
