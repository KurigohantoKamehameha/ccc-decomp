#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_PlayEffect(int kind)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_CreateEffect((Osioki *)g_Osioki, kind, kind);
}
