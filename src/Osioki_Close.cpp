#include "game/osioki.h"

extern "C" Osioki *g_Osioki;

extern "C" void Osioki_Close(void)
{
    if (g_Osioki) {
        g_Osioki->done = 1;
        g_Osioki = 0;
    }
}
