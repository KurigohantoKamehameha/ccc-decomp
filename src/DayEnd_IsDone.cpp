#include "game/day_end_funcs.h"

extern "C" unsigned int g_DayEnd;

int DayEnd_IsDone(void)
{
    return g_DayEnd < 1;
}
