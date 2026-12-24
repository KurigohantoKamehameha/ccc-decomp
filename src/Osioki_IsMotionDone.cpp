#include "game/osioki_globals.h"

extern "C" int Osioki_IsHpMotionDone(int);

extern "C" int Osioki_IsMotionDone(void)
{
    if (!(g_Osioki != 0)) {
        return 1;
    }
    int result = Osioki_IsHpMotionDone((int)g_Osioki);
    return result;
}
