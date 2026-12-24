#include "game/osioki_funcs.h"

extern "C" int g_OsiokiHp;

int Osioki_GetHp(void)
{
    return g_OsiokiHp;
}
