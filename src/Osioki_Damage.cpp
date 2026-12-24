#include "game/osioki_funcs.h"

extern "C" int g_Osioki;

void Osioki_Damage(int p0)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_ApplyDamage((Osioki *)g_Osioki, p0, p0);
}
