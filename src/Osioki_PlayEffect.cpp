#include "game/osioki_funcs.h"

extern "C" int g_Osioki;

void Osioki_PlayEffect(int kind)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_CreateEffect((Osioki *)g_Osioki, kind, kind);
}
