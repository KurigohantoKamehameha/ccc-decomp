#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

void Osioki_Damage(int p0)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_ApplyDamage((Osioki *)g_Osioki, p0, p0);
}
