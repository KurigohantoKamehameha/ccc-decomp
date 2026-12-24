#include "game/osioki_funcs.h"

extern "C" void *g_Osioki;

void Osioki_ShowLayouts(unsigned char a)
{
    if (g_Osioki)
        Osioki_ToggleLayoutFlags((Osioki *)g_Osioki, a);
}
