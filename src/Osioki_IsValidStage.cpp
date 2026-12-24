#include "game/osioki_funcs.h"

extern "C" int g_OsiokiStages[1];

int Osioki_IsValidStage(int k)
{
    for (unsigned i = 0; i < 7; i++)
        if (k == g_OsiokiStages[i])
            return 1;
    return 0;
}
