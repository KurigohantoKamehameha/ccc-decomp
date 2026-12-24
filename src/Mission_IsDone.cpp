#include "game/mission_funcs.h"

extern "C" unsigned int g_Mission;

int Mission_IsDone(void)
{
    return g_Mission < 1;
}
