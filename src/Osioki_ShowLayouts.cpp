#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_ShowLayouts(bool show)
{
    if (g_Osioki)
        Osioki_ToggleLayoutFlags((Osioki *)g_Osioki, show);
}
