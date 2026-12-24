#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_SetMode(int kind, int p1, int p2, int p3)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_StartMode((Osioki *)g_Osioki, kind, p1, p2, p3, p2, p3);
}
