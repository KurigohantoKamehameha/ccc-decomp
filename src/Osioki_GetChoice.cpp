#include "game/osioki_funcs.h"

extern "C" int g_OsiokiChoice;

int Osioki_GetChoice(void)
{
    return g_OsiokiChoice;
}
