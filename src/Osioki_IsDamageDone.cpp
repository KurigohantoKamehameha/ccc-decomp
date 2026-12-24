#include "game/osioki_globals.h"

extern "C" int Osioki_IsDamageMotionDone(int);

extern "C" int Osioki_IsDamageDone(void)
{
    if (!(g_Osioki != 0)) {
        return 1;
    }
    int result = Osioki_IsDamageMotionDone((int)g_Osioki);
    return result;
}
