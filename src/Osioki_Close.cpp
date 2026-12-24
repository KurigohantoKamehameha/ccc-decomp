#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_Osioki) {
        g_Osioki->done = 1;
        g_Osioki = 0;
    }
}
