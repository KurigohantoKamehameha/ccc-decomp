#include "game/osioki.h"

extern "C" Osioki *g_Osioki;

extern "C" void Osioki_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_Osioki) {
        g_Osioki->done = 1;
        g_Osioki = 0;
    }
}
